#include "HashTable.h"

#include <cmath>

bool HashTable::isPrime(std::size_t number) {
    if (number < 2) return false;
    if (number % 2 == 0) return number == 2;
    for (std::size_t divisor = 3; divisor * divisor <= number; divisor += 2) {
        if (number % divisor == 0) return false;
    }
    return true;
}

std::size_t HashTable::nextPrime(std::size_t number) {
    if (number <= 3) return 3;
    if (number % 2 == 0) ++number;
    while (!isPrime(number)) number += 2;
    return number;
}

HashTable::HashTable(std::size_t requestedCapacity, ProbingMethod probingMethod)
    : cells(nextPrime(requestedCapacity)), method(probingMethod) {}

std::size_t HashTable::primaryHash(long long key) const {
    using UnsignedKey = unsigned long long;
    return static_cast<std::size_t>(static_cast<UnsignedKey>(key) % cells.size());
}

std::size_t HashTable::secondaryHash(long long key) const {
    using UnsignedKey = unsigned long long;
    return 1 + static_cast<std::size_t>(static_cast<UnsignedKey>(key) % (cells.size() - 1));
}

std::size_t HashTable::position(long long key, std::size_t attempt) const {
    const std::size_t first = primaryHash(key);
    if (method == ProbingMethod::Linear) return (first + attempt) % cells.size();
    return (first + attempt * secondaryHash(key)) % cells.size();
}

bool HashTable::put(long long key, long long value) {
    lastProbes = 0;
    std::size_t firstDeleted = cells.size();   // «нет подходящего надгробия»

    for (std::size_t attempt = 0; attempt < cells.size(); ++attempt) {
        const std::size_t pos = position(key, attempt);
        Cell& cell = cells[pos];
        ++lastProbes;

        if (cell.state == CellState::Empty) {
            // Ключа в таблице нет: вставляем либо в первое встреченное
            // надгробие, либо в эту пустую ячейку.
            const std::size_t targetIndex =
                (firstDeleted < cells.size()) ? firstDeleted : pos;
            Cell& target = cells[targetIndex];
            if (target.state == CellState::Deleted) --tombstoneCount;
            target.key = key;
            target.value = value;
            target.state = CellState::Occupied;
            ++itemCount;
            return true;
        }

        if (cell.state == CellState::Deleted) {
            if (firstDeleted == cells.size()) firstDeleted = pos;
            continue;   // поиск ключа продолжается, удалённая ячейка не прерывает цепочку
        }

        if (cell.key == key) {
            cell.value = value;
            return true;
        }
    }

    // Свободных ячеек не встретилось, но надгробие может быть использовано.
    if (firstDeleted < cells.size()) {
        Cell& target = cells[firstDeleted];
        target.key = key;
        target.value = value;
        target.state = CellState::Occupied;
        --tombstoneCount;
        ++itemCount;
        return true;
    }
    return false;   // таблица действительно заполнена
}

bool HashTable::get(long long key, long long& value) const {
    lastProbes = 0;
    for (std::size_t attempt = 0; attempt < cells.size(); ++attempt) {
        const Cell& cell = cells[position(key, attempt)];
        ++lastProbes;
        if (cell.state == CellState::Empty) return false;
        if (cell.state == CellState::Occupied && cell.key == key) {
            value = cell.value;
            return true;
        }
    }
    return false;
}

bool HashTable::contains(long long key) const {
    long long ignored = 0;
    return get(key, ignored);
}

bool HashTable::remove(long long key) {
    lastProbes = 0;
    for (std::size_t attempt = 0; attempt < cells.size(); ++attempt) {
        Cell& cell = cells[position(key, attempt)];
        ++lastProbes;
        if (cell.state == CellState::Empty) return false;
        if (cell.state == CellState::Occupied && cell.key == key) {
            // Оставляем надгробие, иначе поиск других ключей
            // оборвётся на этой ячейке раньше времени.
            cell.state = CellState::Deleted;
            --itemCount;
            ++tombstoneCount;
            return true;
        }
    }
    return false;
}

std::vector<std::pair<long long, long long>> HashTable::items() const {
    std::vector<std::pair<long long, long long>> result;
    result.reserve(itemCount);
    for (const Cell& cell : cells) {
        if (cell.state == CellState::Occupied) {
            result.emplace_back(cell.key, cell.value);
        }
    }
    return result;
}

