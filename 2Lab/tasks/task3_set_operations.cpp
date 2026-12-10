#include "tasks.h"
#include "StringSet.h"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

StringSet readSet(const std::string& line) {
    StringSet result;
    std::istringstream input(line);
    std::string value;
    while (input >> value) result.add(value);
    return result;
}

// Результат возвращается перемещением; копирование множества запрещено.
StringSet setUnion(const StringSet& a, const StringSet& b) {
    StringSet result;
    for (const std::string& value : a.values()) result.add(value);
    for (const std::string& value : b.values()) result.add(value);
    return result;
}

StringSet setIntersection(const StringSet& a, const StringSet& b) {
    StringSet result;
    for (const std::string& value : a.values()) {
        if (b.contains(value)) result.add(value);
    }
    return result;
}

StringSet setDifference(const StringSet& a, const StringSet& b) {
    StringSet result;
    for (const std::string& value : a.values()) {
        if (!b.contains(value)) result.add(value);
    }
    return result;
}

void printSet(std::ostream& out, const StringSet& set) {
    std::vector<std::string> values = set.values();
    std::sort(values.begin(), values.end());
    out << '{';
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i) out << ' ';
        out << values[i];
    }
    out << '}';
}

void removeCarriageReturn(std::string& line) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
}

} // namespace

int runTask3(std::istream& in, std::ostream& out) {
    std::string firstLine, secondLine;
    if (!std::getline(in, firstLine)) firstLine.clear();
    if (!std::getline(in, secondLine)) secondLine.clear();
    removeCarriageReturn(firstLine);
    removeCarriageReturn(secondLine);

    StringSet a = readSet(firstLine);
    StringSet b = readSet(secondLine);

    out << "Объединение: ";
    printSet(out, setUnion(a, b));
    out << "\nПересечение: ";
    printSet(out, setIntersection(a, b));
    out << "\nРазность A\\B: ";
    printSet(out, setDifference(a, b));
    out << '\n';
    return 0;
}
