#include "tasks.h"
#include "StringSet.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

bool parseQuery(const std::string& query, std::string& command, std::string& value) {
    std::istringstream input(query);
    std::string extra;
    if (!(input >> command >> std::quoted(value))) return false;
    if (input >> extra) return false;
    return command == "SETADD" || command == "SETDEL" || command == "SET_AT";
}

} // namespace

int runSetFileCommand(const std::string& filename, const std::string& query,
                      std::ostream& out, std::ostream& err) {
    std::string command, value;
    if (!parseQuery(query, command, value)) {
        err << "Ошибка: запрос должен иметь вид SETADD x, SETDEL x или SET_AT x\n";
        return 1;
    }

    StringSet set;
    set.loadFromFile(filename); // Отсутствующий файл означает пустое множество.

    if (command == "SET_AT") {
        out << (set.contains(value) ? "TRUE" : "FALSE") << '\n';
        return 0;
    }

    if (command == "SETADD") set.add(value);
    else set.remove(value);

    if (!set.saveToFile(filename)) {
        err << "Ошибка: не удалось сохранить файл " << filename << '\n';
        return 1;
    }
    out << "OK\n";
    return 0;
}

int runTask2Batch(std::istream& in, std::ostream& out) {
    std::size_t queryCount = 0;
    if (!(in >> queryCount)) {
        out << "Ошибка: ожидалось количество запросов\n";
        return 1;
    }

    std::string line;
    std::getline(in, line);
    StringSet set;
    for (std::size_t i = 0; i < queryCount; ++i) {
        if (!std::getline(in, line)) {
            out << "Ошибка: недостаточно запросов\n";
            return 1;
        }
        std::string command, value;
        if (!parseQuery(line, command, value)) {
            out << "Ошибка в запросе " << (i + 1) << '\n';
            return 1;
        }
        if (command == "SETADD") set.add(value);
        else if (command == "SETDEL") set.remove(value);
        else out << (set.contains(value) ? "TRUE" : "FALSE") << '\n';
    }
    return 0;
}
