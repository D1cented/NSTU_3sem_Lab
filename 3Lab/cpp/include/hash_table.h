#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace lr3 {

class HashTable {
public:
    explicit HashTable(std::size_t bucketCount = 16);

    void insert(const std::string& key, const std::string& value);
    std::optional<std::string> get(const std::string& key) const;
    bool remove(const std::string& key);
    bool contains(const std::string& key) const;

    std::size_t size() const noexcept;
    std::size_t bucketCount() const noexcept;
    bool empty() const noexcept;
    void clear() noexcept;
    std::vector<std::pair<std::string, std::string>> entries() const;

private:
    struct Entry {
        std::string key;
        std::string value;
    };

    static std::uint64_t hash(const std::string& key);
    void rehash(std::size_t newBucketCount);

    std::vector<std::vector<Entry>> buckets_;
    std::size_t size_;
};

} // namespace lr3
