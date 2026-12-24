#pragma once
#include <atomic>
#include <condition_variable>
#include <mutex>

// Спин-лок
class SpinLock {
public:
    SpinLock() = default;
    SpinLock(const SpinLock&) = delete;
    SpinLock& operator=(const SpinLock&) = delete;

    void lock();
    void unlock();

private:
    std::atomic<bool> locked_{false};
};


class SpinWait {
public:
    void spinOnce();
    void reset();

private:
    int count_ = 0;
};


// В C++ готового Monitor нет
class Monitor {
public:
    Monitor() = default;
    Monitor(const Monitor&) = delete;
    Monitor& operator=(const Monitor&) = delete;

    // Поток спит, пока другой не вызовет open().
    void waitUntilOpened();
    // Открыть "гейт" для всех ждущих 
    void open();
    // Захватить внутреннюю блокировку монитора 
    std::unique_lock<std::mutex> lock();

private:
    std::mutex mutex_;
    std::condition_variable cv_;
    bool opened_ = false;
};
