#ifndef LRU_CACHE_H
#define LRU_CACHE_H

#include "DoublyList.h"
#include "HashTable.h"

#include <cstddef>
#include <vector>

// LRU-кэш на собственной хеш-таблице задания 6.
//
// Ключ -> номер слота хранится в HashTable, слот содержит указатель на узел
// двусвязного списка и значение. Список задаёт порядок обращений: голова —
// самая свежая запись, хвост — самая давняя.
class LruCache {
private:
    struct Entry {
        DoublyList::DNode* node = nullptr;
        long long value = 0;
    };

    std::size_t maxSize;
    std::size_t liveCount = 0;
    DoublyList order;
    HashTable index;
    std::vector<Entry> slots;
    std::vector<std::size_t> freeSlots;

    // Пересобирает индекс без надгробий. Вызывается редко,
    // поэтому стоимость O(capacity) распределяется по многим операциям.
    void compactIndex();

public:
    explicit LruCache(std::size_t capacity);

    bool get(long long key, long long& value);
    void put(long long key, long long value);
    std::size_t size() const { return liveCount; }
    std::size_t capacity() const { return maxSize; }
};

#endif

