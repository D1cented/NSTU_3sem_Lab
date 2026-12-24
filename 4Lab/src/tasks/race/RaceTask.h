#pragma once
#include <string>


enum class SyncKind {
    Unsafe,     // без защиты 
    MutexKind,  // std::mutex
    Semaphore,  // std::counting_semaphore<1>
    Barrier,    // std::barrier
    SpinLock,   //  SpinLock
    SpinWait,   // ожидание через SpinWait
    Monitor     //  Monitor 
};

struct RaceOutput {
    long long counter = 0;   // сколько символов якобы добавили
    std::string buffer;      // сами символы
    double ms = 0;           // время работы в миллисекундах
};

// Один запуск гонки: threadsCount потоков, каждый добавляет iterationsPerThread символов.
RaceOutput runRaceOnce(SyncKind kind, int threadsCount, int iterationsPerThread);


void runRaceDemo();
