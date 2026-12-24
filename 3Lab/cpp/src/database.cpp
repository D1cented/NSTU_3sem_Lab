#include "database.h"

#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace lr3 {
namespace {

constexpr std::string_view kMagic = "LR3CPP01";
constexpr std::uint64_t kMaxItems = 1000000;
constexpr std::uint64_t kMaxStringSize = 1000000;

void writeUint64(std::ostream& out, std::uint64_t value) {
    char bytes[8];
    for (std::size_t i = 0; i < 8; ++i) {
        bytes[i] = static_cast<char>((value >> (i * 8)) & std::uint64_t{0xff});
    }
    out.write(bytes, 8);
}

std::uint64_t readUint64(std::istream& in) {
    char bytes[8];
    in.read(bytes, 8);
    if (!in) {
        throw std::runtime_error("Файл повреждён: не хватает данных");
    }
    std::uint64_t value = 0;
    for (std::size_t i = 0; i < 8; ++i) {
        value |= static_cast<std::uint64_t>(static_cast<unsigned char>(bytes[i])) << (i * 8);
    }
    return value;
}

void writeString(std::ostream& out, const std::string& value) {
    writeUint64(out, value.size());
    out.write(value.data(), static_cast<std::streamsize>(value.size()));
}

std::string readString(std::istream& in) {
    const std::uint64_t length = readUint64(in);
    if (length > kMaxStringSize) {
        throw std::runtime_error("Файл повреждён: слишком длинная строка");
    }
    std::string value(static_cast<std::size_t>(length), '\0');
    if (length > 0) {
        in.read(value.data(), static_cast<std::streamsize>(length));
    }
    if (!in) {
        throw std::runtime_error("Файл повреждён: не хватает строки");
    }
    return value;
}

void writeStrings(std::ostream& out, const std::vector<std::string>& values) {
    writeUint64(out, values.size());
    for (const auto& value : values) {
        writeString(out, value);
    }
}

std::vector<std::string> readStrings(std::istream& in) {
    const std::uint64_t count = readUint64(in);
    if (count > kMaxItems) {
        throw std::runtime_error("Файл повреждён: слишком много элементов");
    }
    std::vector<std::string> values;
    values.reserve(static_cast<std::size_t>(count));
    for (std::uint64_t i = 0; i < count; ++i) {
        values.push_back(readString(in));
    }
    return values;
}

void writeEntries(std::ostream& out,
                  const std::vector<std::pair<std::string, std::string>>& entries) {
    writeUint64(out, entries.size());
    for (const auto& entry : entries) {
        writeString(out, entry.first);
        writeString(out, entry.second);
    }
}

std::vector<std::pair<std::string, std::string>> readEntries(std::istream& in) {
    const std::uint64_t count = readUint64(in);
    if (count > kMaxItems) {
        throw std::runtime_error("Файл повреждён: слишком много пар");
    }
    std::vector<std::pair<std::string, std::string>> entries;
    entries.reserve(static_cast<std::size_t>(count));
    for (std::uint64_t i = 0; i < count; ++i) {
        std::string key = readString(in);
        std::string value = readString(in);
        entries.emplace_back(std::move(key), std::move(value));
    }
    return entries;
}

} // namespace

void Database::fillDemo() {
    array_.clear();
    singlyList_.clear();
    doublyList_.clear();
    stack_.clear();
    queue_.clear();
    hashTable_.clear();
    tree_.clear();

    array_.pushBack("alpha");
    array_.pushBack("two words");
    array_.pushBack("");

    singlyList_.pushTail("one");
    singlyList_.pushTail("two");
    singlyList_.pushTail("three");

    doublyList_.pushTail("left");
    doublyList_.pushTail("middle");
    doublyList_.pushTail("right");

    stack_.push("bottom");
    stack_.push("top");

    queue_.push("first");
    queue_.push("second");

    hashTable_.insert("name", "Semyon");
    hashTable_.insert("city", "Novosibirsk");

    for (const char* value : {"A", "B", "C", "D", "E", "F", "G"}) {
        tree_.insert(value);
    }
}

void Database::saveBinary(const std::string& path) const {
    std::ofstream out(path, std::ios::binary);
    if (!out) {
        throw std::runtime_error("Не удалось открыть файл для записи: " + path);
    }
    out.write(kMagic.data(), static_cast<std::streamsize>(kMagic.size()));
    writeStrings(out, array_.values());
    writeStrings(out, singlyList_.values());
    writeStrings(out, doublyList_.values());
    writeStrings(out, stack_.values());
    writeStrings(out, queue_.values());
    writeEntries(out, hashTable_.entries());
    writeStrings(out, tree_.levelOrder());
    if (!out) {
        throw std::runtime_error("Ошибка записи файла: " + path);
    }
}

void Database::loadBinary(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        throw std::runtime_error("Не удалось открыть файл для чтения: " + path);
    }
    char magic[8];
    in.read(magic, static_cast<std::streamsize>(kMagic.size()));
    if (!in || std::string_view(magic, kMagic.size()) != kMagic) {
        throw std::runtime_error("Неверный формат бинарного файла");
    }

    const auto arrayValues = readStrings(in);
    const auto singlyValues = readStrings(in);
    const auto doublyValues = readStrings(in);
    const auto stackValues = readStrings(in);
    const auto queueValues = readStrings(in);
    const auto hashValues = readEntries(in);
    const auto treeValues = readStrings(in);

    Database loaded;
    for (const auto& value : arrayValues) {
        loaded.array_.pushBack(value);
    }
    for (const auto& value : singlyValues) {
        loaded.singlyList_.pushTail(value);
    }
    for (const auto& value : doublyValues) {
        loaded.doublyList_.pushTail(value);
    }
    for (auto it = stackValues.rbegin(); it != stackValues.rend(); ++it) {
        loaded.stack_.push(*it);
    }
    for (const auto& value : queueValues) {
        loaded.queue_.push(value);
    }
    for (const auto& entry : hashValues) {
        loaded.hashTable_.insert(entry.first, entry.second);
    }
    for (const auto& value : treeValues) {
        loaded.tree_.insert(value);
    }
    *this = std::move(loaded);
}

} // namespace lr3
