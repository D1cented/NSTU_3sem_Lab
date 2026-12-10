#include "StringSet.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <sstream>

StringSet::StringSet(std::size_t initialBucketCount)
    : buckets(new SinglyList[initialBucketCount ? initialBucketCount : 1]),
      bucketCount(initialBucketCount ? initialBucketCount : 1),
      itemCount(0) {}

StringSet::~StringSet() {
    delete[] buckets;
}

StringSet::StringSet(StringSet&& other) noexcept
    : buckets(other.buckets), bucketCount(other.bucketCount), itemCount(other.itemCount) {
    other.buckets = nullptr;
    other.bucketCount = 0;
    other.itemCount = 0;
}

StringSet& StringSet::operator=(StringSet&& other) noexcept {
    if (this == &other) return *this;
    delete[] buckets;
    buckets = other.buckets;
    bucketCount = other.bucketCount;
    itemCount = other.itemCount;
    other.buckets = nullptr;
    other.bucketCount = 0;
    other.itemCount = 0;
    return *this;
}

std::uint64_t StringSet::hash(const std::string& value) {
    // FNV-1a: простой способ равномерно распределить строки.
    std::uint64_t result = 14695981039346656037ULL;
    for (unsigned char ch : value) {
        result ^= ch;
        result *= 1099511628211ULL;
    }
    return result;
}

void StringSet::rehash(std::size_t newBucketCount) {
    SinglyList* newBuckets = new SinglyList[newBucketCount];
    for (std::size_t i = 0; i < bucketCount; ++i) {
        for (const std::string& value : buckets[i].values()) {
            newBuckets[hash(value) % newBucketCount].push_head(value);
        }
    }
    delete[] buckets;
    buckets = newBuckets;
    bucketCount = newBucketCount;
}

bool StringSet::add(const std::string& value) {
    if (contains(value)) return false;
    if (itemCount == bucketCount) rehash(bucketCount * 2);

    buckets[hash(value) % bucketCount].push_head(value);
    ++itemCount;
    return true;
}

bool StringSet::remove(const std::string& value) {
    bool removed = buckets[hash(value) % bucketCount].delete_value(value);
    if (removed) --itemCount;
    return removed;
}

bool StringSet::contains(const std::string& value) const {
    return buckets[hash(value) % bucketCount].search(value) >= 0;
}

void StringSet::clear() {
    for (std::size_t i = 0; i < bucketCount; ++i) buckets[i].clear();
    itemCount = 0;
}

std::vector<std::string> StringSet::values() const {
    std::vector<std::string> result;
    for (std::size_t i = 0; i < bucketCount; ++i) {
        std::vector<std::string> bucketValues = buckets[i].values();
        result.insert(result.end(), bucketValues.begin(), bucketValues.end());
    }
    return result;
}

bool StringSet::saveToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) return false;

    std::vector<std::string> sortedValues = values();
    std::sort(sortedValues.begin(), sortedValues.end());
    for (const std::string& value : sortedValues) out << std::quoted(value) << '\n';
    return static_cast<bool>(out);
}

bool StringSet::loadFromFile(const std::string& filename) {
    clear();
    std::ifstream in(filename);
    if (!in) return false;

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::istringstream row(line);
        std::string value;
        if (row >> std::quoted(value)) add(value);
    }
    return true;
}
