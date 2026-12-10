#include "tasks.h"
#include "HashTable.h"

#include <iostream>
#include <string>

namespace {

bool areIsomorphic(const std::string& first, const std::string& second) {
    if (first.size() != second.size()) return false;

    // Две таблицы обеспечивают взаимно однозначное соответствие символов.
    HashTable forward(521, ProbingMethod::DoubleHashing);
    HashTable backward(521, ProbingMethod::DoubleHashing);

    for (std::size_t i = 0; i < first.size(); ++i) {
        const long long a = static_cast<unsigned char>(first[i]);
        const long long b = static_cast<unsigned char>(second[i]);
        long long mapped = 0;

        if (forward.get(a, mapped)) {
            if (mapped != b) return false;
        } else {
            if (backward.contains(b)) return false;
            forward.put(a, b);
            backward.put(b, a);
        }
    }
    return true;
}

void removeCarriageReturn(std::string& line) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
}

} // namespace

int runTask62(std::istream& in, std::ostream& out) {
    std::string first, second;
    if (!std::getline(in, first)) first.clear();
    if (!std::getline(in, second)) second.clear();
    removeCarriageReturn(first);
    removeCarriageReturn(second);

    out << (areIsomorphic(first, second) ? "YES" : "NO") << '\n';
    return 0;
}
