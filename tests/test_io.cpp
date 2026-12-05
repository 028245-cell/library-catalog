#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include <sstream>
#include <string>
#include <vector>

#include "film.h"

// Усі поля двох фільмів збігаються, разом із кодом
static void checkSame(const Film& a, const Film& b) {
    CHECK(a.id() == b.id());
    CHECK(a.title() == b.title());
    CHECK(a.director() == b.director());
    CHECK(a.year() == b.year());
    CHECK(a.durationMin() == b.durationMin());
}

// Три фільми з назвами в одне слово
static std::vector<Film> threeFilms() {
    return {Film("Земля", "Олександр Довженко", 1930, 75, "F-001"),
            Film("Атлантида", "Валентин Васянович", 2019, 106, "F-003"),
            Film("Памфір", "Дмитро Сухолиткий-Собчук", 2022, 102, "F-008")};
}

TEST_CASE("вивід і ввід взаємно обернені: назва з пробілами й лапками") {
    const Film original("Фільм \"Сон\" у літню ніч", "Олександр Довженко", 1930, 75, "F-100");
    std::ostringstream out;
    out << original;
    std::istringstream in(out.str());
    Film restored;
    CHECK(static_cast<bool>(in >> restored));
    checkSame(restored, original);
}

TEST_CASE("вивід і ввід взаємно обернені: три фільми, по одному в рядок") {
    const std::vector<Film> films = threeFilms();
    std::ostringstream out;
    for (const Film& f : films) out << f << '\n';
    std::istringstream in(out.str());
    std::vector<Film> restored;
    Film f;
    while (in >> f) restored.push_back(f);
    REQUIRE(restored.size() == films.size());
    for (std::size_t i = 0; i < films.size(); ++i) checkSame(restored[i], films[i]);
}
