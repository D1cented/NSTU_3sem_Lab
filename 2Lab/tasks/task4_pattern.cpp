#include "tasks.h"
#include "Array.h"

#include <iostream>
#include <string>

namespace {

MyArray toCharacters(const std::string& text) {
    MyArray result;
    for (char ch : text) result.push_back(std::string(1, ch));
    return result;
}

char characterAt(const MyArray& array, std::size_t index) {
    return array.get(index)[0];
}

bool matchesPattern(const std::string& text, const std::string& pattern) {
    MyArray symbols = toCharacters(text);
    MyArray mask = toCharacters(pattern);

    std::size_t textPos = 0, patternPos = 0;
    std::size_t textAfterStar = 0;
    const std::size_t noStar = std::string::npos;
    std::size_t lastStar = noStar;

    while (textPos < symbols.size()) {
        if (patternPos < mask.size() &&
            (characterAt(mask, patternPos) == '?' ||
             characterAt(mask, patternPos) == characterAt(symbols, textPos))) {
            ++textPos;
            ++patternPos;
        } else if (patternPos < mask.size() && characterAt(mask, patternPos) == '*') {
            lastStar = patternPos++;
            textAfterStar = textPos;
        } else if (lastStar != noStar) {
            // Последняя '*' поглощает ещё один символ.
            patternPos = lastStar + 1;
            textPos = ++textAfterStar;
        } else {
            return false;
        }
    }

    while (patternPos < mask.size() && characterAt(mask, patternPos) == '*') ++patternPos;
    return patternPos == mask.size();
}

void removeCarriageReturn(std::string& line) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
}

} // namespace

int runTask4(std::istream& in, std::ostream& out) {
    std::string text, pattern;
    if (!std::getline(in, text)) text.clear();
    if (!std::getline(in, pattern)) pattern.clear();
    removeCarriageReturn(text);
    removeCarriageReturn(pattern);

    out << (matchesPattern(text, pattern) ? "YES" : "NO") << '\n';
    return 0;
}
