#ifndef STRING_SET_H
#define STRING_SET_H

#include "SinglyList.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

// Множество уникальных строк: хеш-таблица с методом цепочек.
class StringSet {
private:
    SinglyList* buckets;
    std::size_t bucketCount;
    std::size_t itemCount;

    static std::uint64_t hash(const std::string& value);
    void rehash(std::size_t newBucketCount);

public:
    explicit StringSet(std::size_t initialBucketCount = 16);
    ~StringSet();

    StringSet(const StringSet&) = delete;
    StringSet& operator=(const StringSet&) = delete;
    StringSet(StringSet&& other) noexcept;
    StringSet& operator=(StringSet&& other) noexcept;

    bool add(const std::string& value);
    bool remove(const std::string& value);
    bool contains(const std::string& value) const;
    void clear();
    std::size_t size() const { return itemCount; }
    std::size_t bucketsSize() const { return bucketCount; }
    std::vector<std::string> values() const;

    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
};

#endif
