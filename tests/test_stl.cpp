#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "doc_series.h"
#include "film.h"
#include "library.h"

// Тестовий набір із восьми фільмів (той самий, що в lab09)
static Library eightFilms() {
    std::vector<std::unique_ptr<LibraryItem>> films;
    films.push_back(std::make_unique<Film>("Земля", "Олександр Довженко", 1930, 75, "F-001"));
    films.push_back(std::make_unique<Film>("Тіні забутих предків", "Сергій Параджанов", 1965, 97, "F-002"));
    films.push_back(std::make_unique<Film>("Атлантида", "Валентин Васянович", 2019, 106, "F-003"));
    films.push_back(std::make_unique<Film>("Арсенал", "Олександр Довженко", 1929, 70, "F-004"));
    films.push_back(std::make_unique<Film>("Кіборги", "Ахтем Сеітаблаєв", 2017, 113, "F-005"));
    films.push_back(std::make_unique<Film>("Відблиск", "Валентин Васянович", 2021, 125, "F-006"));
    films.push_back(std::make_unique<Film>("Мої думки тихі", "Антоніо Лукіч", 2019, 104, "F-007"));
    films.push_back(std::make_unique<Film>("Памфір", "Дмитро Сухолиткий-Собчук", 2022, 102, "F-008"));
    Library lib;
    lib.load(std::move(films));
    return lib;
}

TEST_CASE("findById знаходить наявний фільм") {
    const Library lib = eightFilms();
    const auto it = lib.findById("F-003");
    REQUIRE(it != lib.end());
    CHECK((*it)->title() == "Атлантида");
}

TEST_CASE("findById для відсутнього id повертає end()") {
    const Library lib = eightFilms();
    CHECK(lib.findById("F-999") == lib.end());
}

TEST_CASE("any_of і all_of над каталогом") {
    const Library lib = eightFilms();
    CHECK(lib.anyOf([](const LibraryItem& i) { return i.year() < 1930; }));
    CHECK_FALSE(lib.anyOf([](const LibraryItem& i) { return i.year() > 2025; }));
    CHECK(lib.allOf([](const LibraryItem& i) { return i.viewingMinutes() >= 70; }));
    CHECK_FALSE(lib.allOf([](const LibraryItem& i) { return i.year() > 1950; }));
}
