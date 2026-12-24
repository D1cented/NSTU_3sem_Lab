#include "catch2/catch.hpp"

#include "database.h"

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace {

const std::string kDirectory = "build/lr3_test_data";
const std::string kFile = kDirectory + "/database.bin";

void createDirectory() {
    std::filesystem::create_directories(kDirectory);
}

} // namespace

TEST_CASE("Binary database round trip preserves all structures") {
    createDirectory();
    lr3::Database original;
    original.fillDemo();
    original.array().pushBack("string with spaces");
    original.hashTable().insert("empty", "");
    original.saveBinary(kFile);

    lr3::Database restored;
    restored.loadBinary(kFile);
    REQUIRE(restored.array().values() == original.array().values());
    REQUIRE(restored.singlyList().values() == original.singlyList().values());
    REQUIRE(restored.doublyList().values() == original.doublyList().values());
    REQUIRE(restored.stack().values() == original.stack().values());
    REQUIRE(restored.queue().values() == original.queue().values());
    REQUIRE(restored.hashTable().entries() == original.hashTable().entries());
    REQUIRE(restored.tree().levelOrder() == original.tree().levelOrder());
}

TEST_CASE("Empty database can be saved and loaded") {
    createDirectory();
    lr3::Database original;
    original.saveBinary(kFile);
    lr3::Database restored;
    restored.fillDemo();
    restored.loadBinary(kFile);
    REQUIRE(restored.array().empty());
    REQUIRE(restored.singlyList().empty());
    REQUIRE(restored.doublyList().empty());
    REQUIRE(restored.stack().empty());
    REQUIRE(restored.queue().empty());
    REQUIRE(restored.hashTable().empty());
    REQUIRE(restored.tree().empty());
}

TEST_CASE("Broken or missing binary files are rejected") {
    createDirectory();
    {
        std::ofstream out(kFile, std::ios::binary);
        out << "not a database";
    }
    lr3::Database db;
    REQUIRE_THROWS(db.loadBinary(kFile));
    REQUIRE_THROWS(db.loadBinary(kDirectory + "/missing.bin"));

    lr3::Database original;
    original.fillDemo();
    original.saveBinary(kFile);
    std::ifstream input(kFile, std::ios::binary);
    const std::string bytes((std::istreambuf_iterator<char>(input)),
                            std::istreambuf_iterator<char>());
    input.close();
    {
        std::ofstream out(kFile, std::ios::binary);
        out.write(bytes.data(), 12);
    }
    REQUIRE_THROWS(db.loadBinary(kFile));
}
