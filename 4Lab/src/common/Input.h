#pragma once
#include <iostream>
#include <string>

// Чтение int одной строкой.
inline int readInt(const std::string& prompt, int defaultValue) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line) || line.empty()) {
        return defaultValue;
    }
    try {
        return std::stoi(line);
    } catch (...) {
        return defaultValue;
    }
}

// Чтение текста одной строкой
inline std::string readText(const std::string& prompt, const std::string& defaultValue) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line) || line.empty()) {
        return defaultValue;
    }
    return line;
}
