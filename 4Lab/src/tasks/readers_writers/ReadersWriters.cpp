#include "ReadersWriters.h"

#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

#include "common/Input.h"
#include "common/Timer.h"

ReadersWriters::ReadersWriters(bool writersPriority)
    : writersPriority_(writersPriority) {
}

void ReadersWriters::readLock() {
    std::unique_lock<std::mutex> lock(mutex_);
    waitingReaders_++;

    // Читатель ждёт, пока нет активного писателя, если приоритет у писателей пока нет ждущих писателей.
    readersCv_.wait(lock, [this] {
        return activeWriters_ == 0 && (!writersPriority_ || waitingWriters_ == 0);
    });

    waitingReaders_--;
    activeReaders_++;
}

void ReadersWriters::readUnlock() {
    std::lock_guard<std::mutex> lock(mutex_);
    activeReaders_--;
    if (activeReaders_ == 0) {
        // Читателей не осталось - писатели теперь могут зайти.
        // Будим все
        writersCv_.notify_all();
        readersCv_.notify_all();
    }
}

void ReadersWriters::writeLock() {
    std::unique_lock<std::mutex> lock(mutex_);
    waitingWriters_++;

    // Писатель ждёт, пока не уйдут все читатели и другой писатель.
    writersCv_.wait(lock, [this] {
        return activeReaders_ == 0 && activeWriters_ == 0;
    });

    waitingWriters_--;
    activeWriters_ = 1;
}

void ReadersWriters::writeUnlock() {
    std::lock_guard<std::mutex> lock(mutex_);
    activeWriters_ = 0;
   
    // Приоритет читателей: читатели пройдут, даже если писатель ждёт.
    // Приоритет писателей: читатели увидят waitingWriters_ > 0 и снова уснут.
    readersCv_.notify_all();
    writersCv_.notify_all();
}

void runReadersWritersDemo() {
    const int mode = readInt("Приоритет: 1 - читателей, 2 - писателей (Enter = 1): ", 1);
    const bool writersPriority = (mode == 2);

    int readers = readInt("Число потоков-читателей (Enter = 5): ", 5);
    int writers = readInt("Число потоков-писателей (Enter = 2): ", 2);
    int operations = readInt("Операций на поток (Enter = 3): ", 3);
    if (readers < 1) readers = 1;
    if (writers < 1) writers = 1;
    if (operations < 1) operations = 1;

    ReadersWriters sync(writersPriority);
    std::mutex coutMutex;      
    int sharedData = 0;        // "общий ресурс": писатели прибавляют, читатели читают

    std::cout << "\nПриоритет: " << (writersPriority ? "писателей" : "читателей")
              << ". Читателей: " << readers << ", писателей: " << writers
              << ", операций на поток: " << operations << "\n";

    auto readerFn = [&](int id) {
        for (int i = 0; i < operations; ++i) {
            sync.readLock();
            std::this_thread::sleep_for(std::chrono::milliseconds(10));  // имитация чтения
            const int value = sharedData;
            {
                std::lock_guard<std::mutex> lock(coutMutex);
                std::cout << "Читатель " << id << " прочитал " << value << "\n";
            }
            sync.readUnlock();
        }
    };

    auto writerFn = [&](int id) {
        for (int i = 0; i < operations; ++i) {
            sync.writeLock();
            std::this_thread::sleep_for(std::chrono::milliseconds(15));  // имитация записи
            sharedData++;
            const int value = sharedData;
            {
                std::lock_guard<std::mutex> lock(coutMutex);
                std::cout << "Писатель " << id << " записал " << value << "\n";
            }
            sync.writeUnlock();
        }
    };

    std::vector<std::thread> threads;
    Timer timer;
    timer.start();

    for (int i = 1; i <= writers; ++i) {
        threads.emplace_back(writerFn, i);
    }
    for (int i = 1; i <= readers; ++i) {
        threads.emplace_back(readerFn, i);
    }
    for (auto& t : threads) {
        t.join();
    }
    const double ms = timer.elapsedMs();

    std::cout << "Итог: sharedData = " << sharedData
              << " (писателей " << writers << " x операций " << operations
              << " = " << writers * operations << ")\n";
    std::cout << "Время работы: " << ms << " мс\n";
}
