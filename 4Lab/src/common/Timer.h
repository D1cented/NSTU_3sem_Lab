#pragma once
#include <chrono>

// Аналог StopWatch 
class Timer {
public:
    void start() { start_ = std::chrono::steady_clock::now(); }

    double elapsedMs() const {
        auto now = std::chrono::steady_clock::now();
        return std::chrono::duration<double, std::milli>(now - start_).count();
    }

private:
    std::chrono::steady_clock::time_point start_ = std::chrono::steady_clock::now();
};
