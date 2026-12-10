#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <cstddef>
#include <utility>
#include <vector>

enum class ProbingMethod {
    Linear,
    DoubleHashing
};

// Состояние ячейки. Deleted — «надгробие»: элемент удалён,
// но поиск обязан пройти через эту ячейку дальше по цепочке проб.
enum class CellState {
    Empty,
    Occupied,
    Deleted
};

// Таблица целых ключей и значений с открытой адресацией.
// Используется в заданиях 6.1, 6.2 и как индекс LRU-кэша в задании 7.
class HashTable {
private:
    struct Cell {
        long long key = 0;
        long long value = 0;
        CellState state = CellState::Empty;
    };

    std::vector<Cell> cells;
    std::size_t itemCount = 0;
    std::size_t tombstoneCount = 0;
    ProbingMethod method;
    mutable std::size_t lastProbes = 0;

    static bool isPrime(std::size_t number);
    static std::size_t nextPrime(std::size_t number);
    std::size_t primaryHash(long long key) const;
    std::size_t secondaryHash(long long key) const;
    std::size_t position(long long key, std::size_t attempt) const;

public:
    explicit HashTable(std::size_t requestedCapacity = 101,
                       ProbingMethod probingMethod = ProbingMethod::Linear);

    bool put(long long key, long long value);
    bool get(long long key, long long& value) const;
    bool contains(long long key) const;
    bool remove(long long key);

    // Все занятые пары ключ-значение. Нужны LRU-кэшу для перестроения
    // индекса, когда надгробий становится слишком много.
    std::vector<std::pair<long long, long long>> items() const;

    std::size_t size() const { return itemCount; }
    std::size_t capacity() const { return cells.size(); }
    std::size_t tombstones() const { return tombstoneCount; }
    std::size_t probes() const { return lastProbes; }
    ProbingMethod probingMethod() const { return method; }
};

#endif

