#include "SyncPrimitives.h"

void SpinLock::lock() {
    // Пока занято - крутимся на месте.
    while (locked_.exchange(true, std::memory_order_acquire)) {
#if defined(__x86_64__) || defined(__i386__)
        __builtin_ia32_pause();  // подсказка процессору
#endif
    }
}

void SpinLock::unlock() {
    locked_.store(false, std::memory_order_release);
}

void SpinWait::spinOnce() {
    ++count_;
    if (count_ < 20) {
        return;  // первые разы просто крутимся
    }
#if defined(__x86_64__) || defined(__i386__)
    __builtin_ia32_pause();
#endif
    if (count_ >= 100) {
        // Дальше 
        std::this_thread::yield();
        count_ = 0;
    }
}

void SpinWait::reset() {
    count_ = 0;
}

void Monitor::waitUntilOpened() {
    std::unique_lock<std::mutex> lock(mutex_);
    // Пока ждём, mutex_ отпускается, другие потоки могут работать.
    cv_.wait(lock, [this] { return opened_; });
}

void Monitor::open() {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        opened_ = true;
    }
    cv_.notify_all();  // будим всех
}

std::unique_lock<std::mutex> Monitor::lock() {
    return std::unique_lock<std::mutex>(mutex_);
}
