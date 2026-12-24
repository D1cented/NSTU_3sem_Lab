#include "database.h"

#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace {

void printValues(const std::string& title, const std::vector<std::string>& values) {
    std::cout << title << ": [";
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << values[i];
    }
    std::cout << "]\n";
}

void printDatabase(const lr3::Database& db) {
    printValues("Array", db.array().values());
    printValues("Singly list", db.singlyList().values());
    printValues("Doubly list", db.doublyList().values());
    printValues("Stack (top -> bottom)", db.stack().values());
    printValues("Queue (front -> back)", db.queue().values());
    std::cout << "Hash table: ";
    for (const auto& entry : db.hashTable().entries()) {
        std::cout << entry.first << '=' << entry.second << ' ';
    }
    std::cout << "\n";
    printValues("Tree (level order)", db.tree().levelOrder());
}

int usage() {
    std::cerr << "Usage: lr3_cpp demo <file.bin> | show <file.bin>\n";
    return 1;
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc != 3) {
        return usage();
    }
    const std::string command = argv[1];
    const std::string path = argv[2];
    try {
        lr3::Database db;
        if (command == "demo") {
            db.fillDemo();
            db.saveBinary(path);
        } else if (command == "show") {
            db.loadBinary(path);
        } else {
            return usage();
        }
        printDatabase(db);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
