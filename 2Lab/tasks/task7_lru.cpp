#include "tasks.h"
#include "LruCache.h"

#include <iostream>
#include <string>
#include <vector>

int runTask7(std::istream& in, std::ostream& out) {
    long long capacity = 0, queryCount = 0;
    if (!(in >> capacity >> queryCount) || capacity < 0 || queryCount < 0) {
        out << "Ошибка: ожидались неотрицательные capacity и Q\n";
        return 1;
    }

    LruCache cache(static_cast<std::size_t>(capacity));
    std::vector<long long> answers;

    for (long long i = 0; i < queryCount; ++i) {
        std::string command;
        long long key = 0, value = 0;
        if (!(in >> command >> key)) {
            out << "Ошибка: неполный запрос\n";
            return 1;
        }

        if (command == "SET") {
            if (!(in >> value)) {
                out << "Ошибка: для SET нужно значение\n";
                return 1;
            }
            cache.put(key, value);
        } else if (command == "GET") {
            answers.push_back(cache.get(key, value) ? value : -1);
        } else {
            out << "Ошибка: неизвестная команда " << command << '\n';
            return 1;
        }
    }

    for (std::size_t i = 0; i < answers.size(); ++i) {
        if (i) out << ' ';
        out << answers[i];
    }
    out << '\n';
    return 0;
}
