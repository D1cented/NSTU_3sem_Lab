#include "tasks.h"

#include <iostream>
#include <string>

namespace {

void printUsage(std::ostream& out) {
    out << "Использование:\n"
        << "  ./bin/lr2 1                 Порядок выполнения задач\n"
        << "  ./bin/lr2 2                 Пакетные команды множества\n"
        << "  ./bin/lr2 2 --file F --query Q\n"
        << "  ./bin/lr2 3                 Операции над множествами\n"
        << "  ./bin/lr2 4                 Сопоставление с шаблоном\n"
        << "  ./bin/lr2 5                 Листья двоичного дерева поиска\n"
        << "  ./bin/lr2 6 или 6.1         Сравнение хеш-таблиц\n"
        << "  ./bin/lr2 6.2               Изоморфные строки\n"
        << "  ./bin/lr2 7                 LRU-кэш\n";
}

int runFileMode(int argc, char* argv[], int firstArgument) {
    std::string filename, query;
    for (int i = firstArgument; i < argc; ++i) {
        std::string argument = argv[i];
        if (argument == "--file" && i + 1 < argc) filename = argv[++i];
        else if (argument == "--query" && i + 1 < argc) query = argv[++i];
        else {
            std::cerr << "Ошибка: неизвестный или неполный аргумент " << argument << '\n';
            return 1;
        }
    }
    if (filename.empty() || query.empty()) {
        std::cerr << "Ошибка: укажите --file <путь> и --query <запрос>\n";
        return 1;
    }
    return runSetFileCommand(filename, query, std::cout, std::cerr);
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(std::cout);
        return 0;
    }

    const std::string mode = argv[1];
    if (mode == "--help" || mode == "-h") {
        printUsage(std::cout);
        return 0;
    }
    if (mode == "--file") return runFileMode(argc, argv, 1);
    if (mode == "1") return runTask1(std::cin, std::cout);
    if (mode == "2") {
        return argc > 2 ? runFileMode(argc, argv, 2) : runTask2Batch(std::cin, std::cout);
    }
    if (mode == "3") return runTask3(std::cin, std::cout);
    if (mode == "4") return runTask4(std::cin, std::cout);
    if (mode == "5") return runTask5(std::cin, std::cout);
    if (mode == "6" || mode == "6.1") return runTask61(std::cout);
    if (mode == "6.2") return runTask62(std::cin, std::cout);
    if (mode == "7") return runTask7(std::cin, std::cout);

    std::cerr << "Ошибка: неизвестный режим " << mode << '\n';
    printUsage(std::cerr);
    return 1;
}
