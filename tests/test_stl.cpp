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

TEST_CASE("три порядки сортування") {
    const Library lib = eightFilms();
    const auto years = lib.sorted();
    CHECK(years.front()->title() == "Арсенал");
    CHECK(years.back()->title() == "Памфір");
    const auto titles = lib.sorted(titleLess);
    CHECK(titles[1]->title() == "Атлантида");
    CHECK(titles.back()->title() == "Тіні забутих предків");
    const auto directors = lib.sorted(directorLess);
    CHECK(directors.front()->title() == "Мої думки тихі");
    CHECK(directors.back()->title() == "Тіні забутих предків");
}

TEST_CASE("стабільне сортування: у межах режисера фільми йдуть за роком") {
    const Library lib = eightFilms();
    const auto films = lib.sortedByDirectorThenYear();
    REQUIRE(films.size() == 8);
    CHECK(films[2]->title() == "Атлантида"); // Васянович, 2019
    CHECK(films[3]->title() == "Відблиск");  // Васянович, 2021
    CHECK(films[5]->title() == "Арсенал");   // Довженко, 1929
    CHECK(films[6]->title() == "Земля");     // Довженко, 1930
}

TEST_CASE("вибірка фільмів після 2015 року") {
    const Library lib = eightFilms();
    const auto after2015 = [](const LibraryItem& i) { return i.year() > 2015; };
    const auto found = lib.select(after2015);
    REQUIRE(found.size() == 5);
    CHECK(found[0]->title() == "Атлантида");
    CHECK(found[4]->title() == "Памфір");
    CHECK(lib.countIf(after2015) == 5);
}

TEST_CASE("пошук через індекс дає той самий результат, що й лінійний") {
    const Library lib = eightFilms();
    CHECK(lib.findByIdIndexed("F-005") == lib.findById("F-005"));
    CHECK((*lib.findByIdIndexed("F-005"))->title() == "Кіборги");
    CHECK(lib.findByIdIndexed("F-999") == lib.end());
}

TEST_CASE("групування за режисером в алфавітному порядку") {
    const Library lib = eightFilms();
    const auto groups = lib.groupByDirector();
    REQUIRE(groups.size() == 6);
    CHECK(groups.begin()->first == "Антоніо Лукіч");
    CHECK(groups.rbegin()->first == "Сергій Параджанов");
    REQUIRE(groups.at("Олександр Довженко").size() == 2);
    CHECK(groups.at("Олександр Довженко")[0]->title() == "Земля");
}

TEST_CASE("сумарна тривалість через accumulate і описи через transform") {
    const Library lib = eightFilms();
    CHECK(lib.totalMinutes() == 792);
    const auto texts = lib.descriptions();
    REQUIRE(texts.size() == 8);
    CHECK(texts[0] == "Земля (1930), реж. Олександр Довженко");
}

TEST_CASE("remove-erase змінює розмір каталогу") {
    Library lib;
    lib.add(std::make_unique<Film>("Памфір", "Дмитро Сухолиткий-Собчук", 2022, 102, "F-008"));
    lib.add(std::make_unique<Film>("Атлантида", "Валентин Васянович", 2019, 106, "F-003"));
    lib.add(std::make_unique<Film>("Тіні забутих предків", "Сергій Параджанов", 1965, 97, "F-002"));
    lib.add(std::make_unique<Film>("Земля", "Олександр Довженко", 1930, 75, "F-001"));
    REQUIRE(lib.size() == 4);
    CHECK(lib.removeOlderThan(1970) == 2);
    CHECK(lib.size() == 2);
    CHECK(lib.findByIdIndexed("F-001") == lib.end());
    CHECK(lib.findByIdIndexed("F-003") == lib.findById("F-003"));
}

TEST_CASE("порожній каталог: пошук, вибірка, згортка, сортування, групування") {
    Library lib;
    const auto all = [](const LibraryItem&) { return true; };
    CHECK(lib.findById("F-001") == lib.end());
    CHECK(lib.findByIdIndexed("F-001") == lib.end());
    CHECK(lib.select(all).empty());
    CHECK(lib.countIf(all) == 0);
    CHECK(lib.totalMinutes() == 0);
    CHECK(lib.totalDailyRent() == doctest::Approx(0.0));
    CHECK(lib.longestViewing() == nullptr);
    CHECK(lib.sorted().empty());
    CHECK(lib.groupByDirector().empty());
    CHECK_FALSE(lib.anyOf(all));
    CHECK(lib.allOf([](const LibraryItem&) { return false; })); // all_of на порожньому діапазоні - true
    CHECK(lib.removeOlderThan(2000) == 0);
}

TEST_CASE("серіал не потрапляє в групування, але входить у сумарну тривалість") {
    Library lib;
    lib.add(std::make_unique<Film>("Земля", "Олександр Довженко", 1930, 75, "F-001"));
    lib.add(std::make_unique<DocSeries>("D-001", "Таємниці Карпат", 2021, 6));
    CHECK(lib.groupByDirector().size() == 1);
    CHECK(lib.totalMinutes() == 75 + 270);
}
