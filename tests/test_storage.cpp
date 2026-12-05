#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include <memory>
#include <sstream>
#include <string>

#include "BinaryIO.h"
#include "Errors.h"
#include "doc_series.h"
#include "film.h"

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

// Запис у рядковий потік і читання назад через фабрику, як у файлі
static std::unique_ptr<LibraryItem> roundTrip(const LibraryItem& item) {
    std::stringstream ss;
    item.serialize(ss);
    auto restored = makeItem(readU16(ss));
    restored->deserialize(ss);
    return restored;
}

TEST_CASE("круговий тест: фільм") {
    Film original("Тіні забутих предків", "Сергій Параджанов", 1965, 97, "F-002");
    original.setMedium("Blu-ray");
    const auto restored = roundTrip(original);
    const auto& film = dynamic_cast<const Film&>(*restored);
    CHECK(film.id() == original.id());
    CHECK(film.title() == original.title());
    CHECK(film.director() == original.director());
    CHECK(film.year() == original.year());
    CHECK(film.durationMin() == original.durationMin());
    CHECK(film.medium() == original.medium());
}

TEST_CASE("круговий тест: документальний серіал") {
    const DocSeries original("D-001", "Таємниці Карпат", 2021, 6);
    const auto restored = roundTrip(original);
    const auto& series = dynamic_cast<const DocSeries&>(*restored);
    CHECK(series.id() == original.id());
    CHECK(series.title() == original.title());
    CHECK(series.year() == original.year());
    CHECK(series.episodes() == original.episodes());
}

TEST_CASE("фабрика: невідомий тег дає StorageError") {
    CHECK_THROWS_AS(makeItem(99), StorageError);
}
