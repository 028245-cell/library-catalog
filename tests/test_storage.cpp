#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include <sstream>
#include <string>

#include "BinaryIO.h"
#include "Errors.h"

TEST_CASE("примітиви: числа й рядок з кирилицею читаються назад") {
    std::stringstream ss;
    writeU16(ss, 1930);
    writeU32(ss, 4000000000u);
    writeU64(ss, 1234567890123u);
    writeDouble(ss, 25.5);
    writeString(ss, "Тіні забутих предків");
    CHECK(readU16(ss) == 1930);
    CHECK(readU32(ss) == 4000000000u);
    CHECK(readU64(ss) == 1234567890123u);
    CHECK(readDouble(ss) == 25.5);
    CHECK(readString(ss) == "Тіні забутих предків");
}

TEST_CASE("примітиви: обірваний потік дає StorageError") {
    std::stringstream ss;
    writeU32(ss, 7);
    std::stringstream cut(ss.str().substr(0, 3)); // лише 3 байти з 4
    CHECK_THROWS_AS(readU32(cut), StorageError);
}

TEST_CASE("примітиви: довжина рядка більша за залишок дає StorageError") {
    std::stringstream ss;
    writeU32(ss, 1000); // заявлено 1000 байтів
    ss << "Земля";      // а є лише 10
    CHECK_THROWS_AS(readString(ss), StorageError);
}
