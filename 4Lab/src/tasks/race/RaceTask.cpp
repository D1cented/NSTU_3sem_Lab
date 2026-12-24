#include "RaceTask.h"

#include <atomic>
#include <barrier>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <random>
#include <semaphore>
#include <thread>
#include <vector>

#include "common/Input.h"
#include "sync/SyncPrimitives.h"
#include "common/Timer.h"

namespace {

// Случайный печатный символ ASCII
char randomChar(std::mt19937& rng) {
    std::uniform_int_distribution<int> dist(33, 126);
    return static_cast<char>(dist(rng));
}

const char* syncName(SyncKind kind) {
    switch (kind) {
        case SyncKind::Unsafe:    return "Без синхронизации (!)";
        case SyncKind::MutexKind: return "Mutex";
        case SyncKind::Semaphore: return "Semaphore";
        case SyncKind::Barrier:   return "Barrier";
        case SyncKind::SpinLock:  return "SpinLock";
        case SyncKind::SpinWait:  return "SpinWait";
        case SyncKind::Monitor:   return "Monitor";
    }
    return "?";
}

}  // namespace

RaceOutput runRaceOnce(SyncKind kind, int threadsCount, int iterationsPerThread) {
    RaceOutput out;
    if (threadsCount <= 0 || iterationsPerThread <= 0) {
        return out;
    }
    const int total = threadsCount * iterationsPerThread;

    // --- Случай 1: Barrier. ---
    // Barrier только собирает потоки в одной точке.
    // Поэтому каждый поток пишет в свою строку, а соединяем их после join.
    if (kind == SyncKind::Barrier) {
        std::vector<std::string> slots(static_cast<size_t>(threadsCount));
        for (auto& s : slots) {
            s.reserve(static_cast<size_t>(iterationsPerThread));
        }

        std::barrier startLine(threadsCount);
        std::vector<std::thread> threads;
        Timer timer;
        timer.start();

        for (int id = 0; id < threadsCount; ++id) {
            threads.emplace_back([&, id] {
                std::mt19937 rng(12345 + id * 1000);
                startLine.arrive_and_wait();  // ждём, пока все подойдут (честный старт гонки)
                for (int i = 0; i < iterationsPerThread; ++i) {
                    slots[static_cast<size_t>(id)].push_back(randomChar(rng));
                }
            });
        }
        for (auto& t : threads) {
            t.join();
        }
        out.ms = timer.elapsedMs();

        for (const auto& s : slots) {
            out.counter += static_cast<long long>(s.size());
            out.buffer += s;
        }
        return out;
    }

    // --- Случай 2: без синхронизации. ---
    // Счётчик общий и без защиты: потерянные обновления
    
    if (kind == SyncKind::Unsafe) {
        volatile long long counter = 0;
        std::vector<std::string> slots(static_cast<size_t>(threadsCount));
        for (auto& s : slots) {
            s.reserve(static_cast<size_t>(iterationsPerThread));
        }

        std::vector<std::thread> threads;
        Timer timer;
        timer.start();

        for (int id = 0; id < threadsCount; ++id) {
            threads.emplace_back([&, id] {
                std::mt19937 rng(12345 + id * 1000);
                for (int i = 0; i < iterationsPerThread; ++i) {
                    slots[static_cast<size_t>(id)].push_back(randomChar(rng));
                    ++counter;  // гонка: два потока могут прочитать одно значение и потерять +1
                }
            });
        }
        for (auto& t : threads) {
            t.join();
        }
        out.ms = timer.elapsedMs();
        out.counter = counter;
        for (const auto& s : slots) {
            out.buffer += s;
        }
        return out;
    }

    // --- Случаи 3+ : общая строка и общий счётчик под защитой примитива. ---
    std::string buffer;
    buffer.reserve(static_cast<size_t>(total));  // чтобы push_back не реаллоцировал память на ходу
    long long counter = 0;

    std::mutex mutex;
    std::counting_semaphore<1> semaphore(1);
    SpinLock spinLock;
    Monitor monitor;
    std::atomic<int> turn{0};  // для SpinWait: чей сейчас ход

    std::vector<std::thread> threads;
    Timer timer;
    timer.start();

    for (int id = 0; id < threadsCount; ++id) {
        threads.emplace_back([&, id] {
            std::mt19937 rng(12345 + id * 1000);

            if (kind == SyncKind::Monitor) {
                monitor.waitUntilOpened();  // сначала спим на мониторе, ждём команду старта
            }

            for (int i = 0; i < iterationsPerThread; ++i) {
                const char c = randomChar(rng);  // символ готовим ДО критической секции

                switch (kind) {
                    case SyncKind::MutexKind: {
                        std::lock_guard<std::mutex> lock(mutex);
                        buffer.push_back(c);
                        ++counter;
                        break;
                    }
                    case SyncKind::Semaphore: {
                        semaphore.acquire();
                        buffer.push_back(c);
                        ++counter;
                        semaphore.release();
                        break;
                    }
                    case SyncKind::SpinLock: {
                        spinLock.lock();
                        buffer.push_back(c);
                        ++counter;
                        spinLock.unlock();
                        break;
                    }
                    case SyncKind::SpinWait: {
                        // Ход строго по кругу: 0,1,2,...,0,1,2...
                        const int myTurn = i * threadsCount + id;
                        SpinWait wait;
                        while (turn.load(std::memory_order_acquire) != myTurn) {
                            wait.spinOnce();  // крутимся, но иногда отдаём процессор
                        }
                        buffer.push_back(c);
                        ++counter;
                        turn.store(myTurn + 1, std::memory_order_release);
                        break;
                    }
                    case SyncKind::Monitor: {
                        auto lock = monitor.lock();
                        buffer.push_back(c);
                        ++counter;
                        break;
                    }
                    default:
                        break;  // Unsafe и Barrier обработаны выше
                }
            }
        });
    }

    if (kind == SyncKind::Monitor) {
        monitor.open();  // все потоки уже запущены, теперь отпускаем их одновременно
    }

    for (auto& t : threads) {
        t.join();
    }
    out.ms = timer.elapsedMs();
    out.counter = counter;
    out.buffer = std::move(buffer);
    return out;
}

void runRaceDemo() {
    int threadsCount = readInt("Число потоков (Enter = 4): ", 4);
    int iterations = readInt("Символов на поток (Enter = 20000): ", 20000);
    if (threadsCount < 1) threadsCount = 1;
    if (threadsCount > 64) threadsCount = 64;
    if (iterations < 1) iterations = 1;
    if (iterations > 1000000) iterations = 1000000;

    const long long expected = 1LL * threadsCount * iterations;
    const int repeats = 3;  // три запуска и среднее

    const SyncKind kinds[] = {
        SyncKind::Unsafe, SyncKind::MutexKind, SyncKind::Semaphore, SyncKind::Barrier,
        SyncKind::SpinLock, SyncKind::SpinWait, SyncKind::Monitor,
    };

    std::string sample;
    std::cout << "\nГонка: потоков: " << threadsCount << ", символов на поток: " << iterations
              << ", всего: " << expected << ". Каждый примитив по "
              << repeats << " раза.\n";
    std::cout << std::left << std::setw(26) << "Примитив"
              << std::setw(18) << "Время, мс"
              << std::setw(16) << "Символов"
              << std::setw(16) << "Счётчик"
              << "Проверка\n";
    std::cout << std::string(80, '-') << "\n";

    for (SyncKind kind : kinds) {
        double sumMs = 0.0;
        bool ok = true;
        RaceOutput last;
        for (int r = 0; r < repeats; ++r) {
            last = runRaceOnce(kind, threadsCount, iterations);
            sumMs += last.ms;
            if (last.counter != expected || static_cast<long long>(last.buffer.size()) != expected) {
                ok = false;
            }
            if (kind == SyncKind::MutexKind && r == 0) {
                sample = last.buffer;
            }
        }
        std::cout << std::left << std::setw(26) << syncName(kind)
                  << std::fixed << std::setprecision(2) << std::setw(16) << (sumMs / repeats)
                  << std::setw(14) << last.buffer.size()
                  << std::setw(14) << last.counter
                  << (ok ? "OK" : "НЕ OK") << "\n";
    }

    std::cout << "\nПервые 60 символов (вариант с Mutex):\n";
    std::cout << sample.substr(0, 60) << "\n";
    std::cout << "Без синхронизации счётчик обычно меньше нормы - это и есть гонка.\n";
}
