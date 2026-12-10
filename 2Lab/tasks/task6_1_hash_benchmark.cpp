#include "tasks.h"
#include "HashTable.h"

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <numeric>
#include <random>
#include <string>
#include <vector>

namespace {

enum class KeyDistribution {
    Sequential,
    Random,
    SameHome
};

struct Measurement {
    std::size_t inserted = 0;
    std::size_t insertProbes = 0;
    std::size_t searchProbes = 0;
    long long insertMicroseconds = 0;
    long long searchMicroseconds = 0;
};

std::vector<long long> makeKeys(std::size_t count, std::size_t modulus,
                                KeyDistribution distribution) {
    std::vector<long long> keys;
    if (distribution == KeyDistribution::Random) {
        keys.resize(modulus * 2);
        std::iota(keys.begin(), keys.end(), 0);
        std::shuffle(keys.begin(), keys.end(), std::mt19937(2026));
        keys.resize(count);
    } else {
        keys.reserve(count);
        for (std::size_t i = 0; i < count; ++i) {
            keys.push_back(distribution == KeyDistribution::SameHome
                               ? static_cast<long long>(i * modulus)
                               : static_cast<long long>(i));
        }
    }
    return keys;
}

Measurement measure(const std::vector<long long>& keys, std::size_t capacity,
                    ProbingMethod method) {
    HashTable table(capacity, method);
    Measurement result;

    auto start = std::chrono::steady_clock::now();
    for (long long key : keys) {
        if (table.put(key, key * 10)) ++result.inserted;
        result.insertProbes += table.probes();
    }
    auto middle = std::chrono::steady_clock::now();
    for (long long key : keys) {
        long long value = 0;
        table.get(key, value);
        result.searchProbes += table.probes();
    }
    auto finish = std::chrono::steady_clock::now();

    result.insertMicroseconds =
        std::chrono::duration_cast<std::chrono::microseconds>(middle - start).count();
    result.searchMicroseconds =
        std::chrono::duration_cast<std::chrono::microseconds>(finish - middle).count();
    return result;
}

long long median(std::vector<long long> values) {
    std::sort(values.begin(), values.end());
    return values[values.size() / 2];
}

std::string distributionName(KeyDistribution distribution) {
    if (distribution == KeyDistribution::Sequential) return "sequential";
    if (distribution == KeyDistribution::Random) return "random";
    return "same_home";
}

} // namespace

int runTask61(std::ostream& out) {
    constexpr std::size_t capacity = 1009;
    constexpr int repetitions = 5;
    const int loads[] = {40, 70, 90};
    const KeyDistribution distributions[] = {
        KeyDistribution::Sequential, KeyDistribution::Random, KeyDistribution::SameHome
    };
    const ProbingMethod methods[] = {ProbingMethod::Linear, ProbingMethod::DoubleHashing};

    out << "capacity=" << capacity << ", repetitions=" << repetitions << '\n';
    out << std::left << std::setw(8) << "method"
        << std::setw(12) << "keys"
        << std::setw(7) << "load"
        << std::setw(9) << "inserted"
        << std::setw(14) << "ins_probes"
        << std::setw(14) << "get_probes"
        << std::setw(11) << "ins_us"
        << "get_us\n";

    for (KeyDistribution distribution : distributions) {
        for (int load : loads) {
            const std::size_t count = capacity * static_cast<std::size_t>(load) / 100;
            const std::vector<long long> keys = makeKeys(count, capacity, distribution);

            for (ProbingMethod method : methods) {
                std::vector<long long> insertTimes, searchTimes;
                Measurement common;
                for (int run = 0; run < repetitions; ++run) {
                    Measurement current = measure(keys, capacity, method);
                    common = current;
                    insertTimes.push_back(current.insertMicroseconds);
                    searchTimes.push_back(current.searchMicroseconds);
                }

                out << std::left << std::setw(8)
                    << (method == ProbingMethod::Linear ? "linear" : "double")
                    << std::setw(12) << distributionName(distribution)
                    << std::setw(7) << (std::to_string(load) + "%")
                    << std::setw(9) << common.inserted
                    << std::setw(14) << common.insertProbes
                    << std::setw(14) << common.searchProbes
                    << std::setw(11) << median(insertTimes)
                    << median(searchTimes) << '\n';
            }
        }
    }
    return 0;
}
