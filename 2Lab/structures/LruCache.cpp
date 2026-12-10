#include "LruCache.h"

#include <string>
#include <utility>

namespace {
// Индекс должен быть разреженным: ёмкость примерно вдвое больше числа
// записей, чтобы цепочки проб оставались короткими даже с надгробиями.
std::size_t indexCapacityFor(std::size_t cacheCapacity) {
    return 2 * cacheCapacity + 17;
}
}  // namespace

LruCache::LruCache(std::size_t capacity)
    : maxSize(capacity),
      index(indexCapacityFor(capacity), ProbingMethod::DoubleHashing) {
    slots.reserve(capacity);
    freeSlots.reserve(capacity);
}

bool LruCache::get(long long key, long long& value) {
    long long slot = 0;
    if (!index.get(key, slot)) return false;

    Entry& entry = slots[static_cast<std::size_t>(slot)];
    order.moveToFront(entry.node);
    value = entry.value;
    return true;
}

void LruCache::put(long long key, long long value) {
    if (maxSize == 0) return;

    long long existingSlot = 0;
    if (index.get(key, existingSlot)) {
        Entry& entry = slots[static_cast<std::size_t>(existingSlot)];
        entry.value = value;
        order.moveToFront(entry.node);
        return;
    }

    if (liveCount == maxSize) {
        // Хвост списка — самая давняя запись. Ключ восстанавливаем
        // из узла: именно он хранится там как строка.
        DoublyList::DNode* oldest = order.tailNode();
        const long long oldestKey = std::stoll(oldest->val);

        long long oldestSlot = 0;
        if (index.get(oldestKey, oldestSlot)) {
            slots[static_cast<std::size_t>(oldestSlot)] = Entry{};
            freeSlots.push_back(static_cast<std::size_t>(oldestSlot));
        }
        index.remove(oldestKey);
        order.removeNode(oldest);
        --liveCount;
    }

    std::size_t slot = 0;
    if (!freeSlots.empty()) {
        slot = freeSlots.back();
        freeSlots.pop_back();
    } else {
        slots.emplace_back();
        slot = slots.size() - 1;
    }

    DoublyList::DNode* node = order.pushHeadNode(std::to_string(key));
    slots[slot] = Entry{node, value};
    index.put(key, static_cast<long long>(slot));
    ++liveCount;

    // Надгробия удлиняют пробы. Когда их становится много, индекс
    // пересобирается заново по живым записям.
    if (index.tombstones() > maxSize / 2 + 4) compactIndex();
}

void LruCache::compactIndex() {
    const std::vector<std::pair<long long, long long>> live = index.items();
    HashTable fresh(index.capacity(), index.probingMethod());
    for (const auto& item : live) fresh.put(item.first, item.second);
    index = std::move(fresh);
}

