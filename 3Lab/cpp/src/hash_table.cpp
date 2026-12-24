#include "hash_table.h"

#include <algorithm>

namespace lr3 {

HashTable::HashTable(std::size_t bucketCount)
    : buckets_(bucketCount == 0 ? 1 : bucketCount), size_(0) {}

std::uint64_t HashTable::hash(const std::string& key) {
    std::uint64_t result = 14695981039346656037ULL;
    for (unsigned char c : key) {
        result ^= c;
        result *= 1099511628211ULL;
    }
    return result;
}

void HashTable::rehash(std::size_t newBucketCount) {
    if (newBucketCount == 0) {
        newBucketCount = 1;
    }
    std::vector<std::vector<Entry>> newBuckets(newBucketCount);
    for (auto& bucket : buckets_) {
        for (auto& entry : bucket) {
            const std::size_t index = static_cast<std::size_t>(hash(entry.key) % newBucketCount);
            newBuckets[index].push_back(std::move(entry));
        }
    }
    buckets_.swap(newBuckets);
}

void HashTable::insert(const std::string& key, const std::string& value) {
    std::size_t index = static_cast<std::size_t>(hash(key) % buckets_.size());
    for (auto& entry : buckets_[index]) {
        if (entry.key == key) {
            entry.value = value;
            return;
        }
    }
    if ((size_ + 1) * 4 > buckets_.size() * 3) {
        rehash(buckets_.size() * 2);
        index = static_cast<std::size_t>(hash(key) % buckets_.size());
    }
    buckets_[index].push_back(Entry{key, value});
    ++size_;
}

std::optional<std::string> HashTable::get(const std::string& key) const {
    const std::size_t index = static_cast<std::size_t>(hash(key) % buckets_.size());
    for (const auto& entry : buckets_[index]) {
        if (entry.key == key) {
            return entry.value;
        }
    }
    return std::nullopt;
}

bool HashTable::remove(const std::string& key) {
    const std::size_t index = static_cast<std::size_t>(hash(key) % buckets_.size());
    auto& bucket = buckets_[index];
    for (auto it = bucket.begin(); it != bucket.end(); ++it) {
        if (it->key == key) {
            bucket.erase(it);
            --size_;
            return true;
        }
    }
    return false;
}

bool HashTable::contains(const std::string& key) const {
    return get(key).has_value();
}

std::size_t HashTable::size() const noexcept {
    return size_;
}

std::size_t HashTable::bucketCount() const noexcept {
    return buckets_.size();
}

bool HashTable::empty() const noexcept {
    return size_ == 0;
}

void HashTable::clear() noexcept {
    for (auto& bucket : buckets_) {
        bucket.clear();
    }
    size_ = 0;
}

std::vector<std::pair<std::string, std::string>> HashTable::entries() const {
    std::vector<std::pair<std::string, std::string>> result;
    result.reserve(size_);
    for (const auto& bucket : buckets_) {
        for (const auto& entry : bucket) {
            result.emplace_back(entry.key, entry.value);
        }
    }
    std::sort(result.begin(), result.end(), [](const auto& left, const auto& right) {
        if (left.first != right.first) {
            return left.first < right.first;
        }
        return left.second < right.second;
    });
    return result;
}

} // namespace lr3
