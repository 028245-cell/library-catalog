#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include "Catalog.h"
#include "Errors.h"
#include "actor_list.h"
#include "film.h"
#include "library.h"

// ЛР10 крок 6: обіцянки noexcept перевіряються ще під час компіляції
static_assert(std::is_nothrow_move_constructible<ActorList>::value, "переміщення ActorList має бути noexcept");
static_assert(std::is_nothrow_move_assignable<ActorList>::value, "присвоєння переміщенням ActorList має бути noexcept");
static_assert(std::is_nothrow_swappable<ActorList>::value, "swap для ActorList має бути noexcept");
static_assert(std::is_nothrow_move_constructible<Catalog<Film>>::value, "переміщення Catalog має бути noexcept");
static_assert(std::is_nothrow_move_constructible<Library>::value, "переміщення Library має бути noexcept");
static_assert(std::is_nothrow_move_assignable<Library>::value, "присвоєння переміщенням Library має бути noexcept");

// Каталог із трьох фільмів для тестів
static Library threeFilms() {
    Library lib;
    lib.add(std::make_unique<Film>("Земля", "Олександр Довженко", 1930, 75, "F-001"));
    lib.add(std::make_unique<Film>("Атлантида", "Валентин Васянович", 2019, 106, "F-003"));
    lib.add(std::make_unique<Film>("Памфір", "Дмитро Сухолиткий-Собчук", 2022, 102, "F-008"));
    return lib;
}

TEST_CASE("getById: відсутній код кидає FilmNotFound, наявний - ні") {
    const Library lib = threeFilms();
    CHECK_THROWS_AS(lib.getById("F-404"), FilmNotFound);
    CHECK_NOTHROW(lib.getById("F-003"));
    CHECK(lib.getById("F-003").title() == "Атлантида");
}

TEST_CASE("FilmNotFound ловиться через базу LibraryError і std::runtime_error") {
    const Library lib = threeFilms();
    CHECK_THROWS_AS(lib.getById("F-404"), LibraryError);
    CHECK_THROWS_AS(lib.getById("F-404"), std::runtime_error);
    CHECK_NOTHROW(lib.getById("F-001"));
}

TEST_CASE("what() і поле id() містять код, якого не знайшли") {
    const Library lib = threeFilms();
    try {
        lib.getById("F-404");
        FAIL("виняток не кинуто");
    } catch (const FilmNotFound& e) {
        CHECK(std::string(e.what()).find("F-404") != std::string::npos);
        CHECK(e.id() == "F-404");
    }
    CHECK_NOTHROW(lib.getById("F-008"));
}

TEST_CASE("конструктор із тривалістю поза межами кидає InvalidRecord") {
    CHECK_THROWS_AS(Film("Відблиск", "Валентин Васянович", 2021, 0), InvalidRecord);
    CHECK_THROWS_AS(Film("Відблиск", "Валентин Васянович", 2021, 1250), InvalidRecord);
    CHECK_NOTHROW(Film("Відблиск", "Валентин Васянович", 2021, 125));
}

TEST_CASE("findById на тому самому коді не кидає, а повертає end()") {
    const Library lib = threeFilms();
    CHECK_NOTHROW(lib.findById("F-404"));
    CHECK(lib.findById("F-404") == lib.end());
    CHECK_THROWS_AS(lib.getById("F-404"), FilmNotFound);
}

TEST_CASE("importBatch: дублікат в останньому записі не змінює каталог") {
    Library lib = threeFilms();
    const auto before = lib.descriptions();
    const std::vector<Film> bad{Film("Хайтарма", "Ахтем Сеітаблаєв", 2013, 99, "F-011"),
                                Film("Земля", "Олександр Довженко", 1930, 75, "F-001")};
    CHECK_THROWS_AS(lib.importBatch(bad), DuplicateId);
    CHECK(lib.size() == 3);
    CHECK(lib.descriptions() == before);
    CHECK(lib.findByIdIndexed("F-011") == lib.end());
    const std::vector<Film> good{Film("Хайтарма", "Ахтем Сеітаблаєв", 2013, 99, "F-011")};
    CHECK_NOTHROW(lib.importBatch(good));
    CHECK(lib.size() == 4);
}

TEST_CASE("після невдалого імпорту каталог працездатний") {
    Library lib = threeFilms();
    const std::vector<Film> bad{Film("Земля", "Олександр Довженко", 1930, 75, "F-001")};
    CHECK_THROWS_AS(lib.importBatch(bad), DuplicateId);
    CHECK_NOTHROW(lib.add(std::make_unique<Film>("Кіборги", "Ахтем Сеітаблаєв", 2017, 113, "F-005")));
    CHECK(lib.size() == 4);
    CHECK(lib.getById("F-005").title() == "Кіборги");
}

TEST_CASE("setDuration з поганим значенням кидає InvalidRecord і не змінює фільм") {
    Film f("Земля", "Олександр Довженко", 1930, 75);
    CHECK_THROWS_AS(f.setDuration(0), InvalidRecord);
    CHECK(f.durationMin() == 75);
    CHECK_NOTHROW(f.setDuration(80));
    CHECK(f.durationMin() == 80);
}

// Тип-пустушка: конструктор копіювання кидає, тому clone() теж кидає
static int gDummyLive = 0;
class Dummy final : public LibraryItem {
public:
    Dummy() : LibraryItem{"X-001", "Пустушка", 2026} { ++gDummyLive; }
    Dummy(const Dummy& other) : LibraryItem(other) { throw std::runtime_error("копіювання пустушки"); }
    ~Dummy() override { --gDummyLive; }
    std::string describe() const override { return "пустушка"; }
    int viewingMinutes() const override { return 1; }
    double dailyRent() const override { return 1.0; }
    Dummy* clone() const override { return new Dummy(*this); }
    void serialize(std::ostream&) const override {}
    void deserialize(std::istream&) override {}
    std::uint16_t typeTag() const override { return 0; }
};

TEST_CASE("кидаючий конструктор копіювання посеред importBatch не дає витоку") {
    const int films = Film::liveCount();
    {
        Library lib = threeFilms();
        lib.add(std::make_unique<Dummy>());
        const std::vector<Film> batch{Film("Кіборги", "Ахтем Сеітаблаєв", 2017, 113, "F-005")};
        CHECK_THROWS_AS(lib.importBatch(batch), std::runtime_error);
        CHECK(lib.size() == 4);
        CHECK(gDummyLive == 1);
        CHECK_NOTHROW(lib.getById("X-001"));
    }
    CHECK(gDummyLive == 0);
    CHECK(Film::liveCount() == films);
}
