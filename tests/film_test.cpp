#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include <stdexcept>
#include <string>

#include "film.h"
#include "viewer.h"

// Друг класу Film: дає тестам доступ до checkInvariant().
class FilmInspector {
public:
    static bool ok(const Film& f) { return f.checkInvariant(); }
};

// Коректний фільм тепер створюється одним рядком - конструктором.
Film makeFilm() {
    return Film{"Tini zabutykh predkiv", "Serhii Paradzhanov", 1965, 97};
}

TEST_CASE("Film(): порожній, але коректний фільм") {
    Film f;
    CHECK(FilmInspector::ok(f));
    CHECK(f.title() == "Без назви");
    CHECK(f.director().empty());
    CHECK(f.year() == 1888);
    CHECK(f.totalLicenses() == 0);
}

TEST_CASE("explicit Film(title): рік і тривалість за замовчуванням") {
    Film f{std::string("Кобзар")};
    CHECK(FilmInspector::ok(f));
    CHECK(f.title() == "Кобзар");
    CHECK(f.year() == 1888);
    CHECK(f.durationMin() == 1);
}

TEST_CASE("повний конструктор зберігає всі значення") {
    Film f = makeFilm();
    CHECK(FilmInspector::ok(f));
    CHECK(f.title() == "Tini zabutykh predkiv");
    CHECK(f.director() == "Serhii Paradzhanov");
    CHECK(f.year() == 1965);
    CHECK(f.durationMin() == 97);
}

TEST_CASE("погана назва чи режисер: виняток invalid_argument") {
    CHECK_THROWS_AS(Film("", "", 2000, 90), std::invalid_argument);
    CHECK_THROWS_AS(Film("   ", "", 2000, 90), std::invalid_argument);
    CHECK_THROWS_AS(Film(std::string(101, 'a'), "", 2000, 90),
                    std::invalid_argument);
    CHECK_THROWS_AS(Film("Назва", "   ", 2000, 90), std::invalid_argument);
    CHECK_THROWS_AS(Film(std::string("")), std::invalid_argument);
}

TEST_CASE("поганий рік чи тривалість: виняток out_of_range") {
    CHECK_THROWS_AS(Film("Назва", "", 1887, 90), std::out_of_range);
    CHECK_THROWS_AS(Film("Назва", "", 2027, 90), std::out_of_range);
    CHECK_THROWS_AS(Film("Назва", "", 2000, 0), std::out_of_range);
    CHECK_THROWS_AS(Film("Назва", "", 2000, 601), std::out_of_range);
}

TEST_CASE("невдалий конструктор не залишає живого об'єкта") {
    const int before = Film::liveCount();
    CHECK_THROWS_AS(Film("", "", 2000, 90), std::invalid_argument);
    CHECK(Film::liveCount() == before);
}

TEST_CASE("копія коректна, лічильник парний") {
    const int before = Film::liveCount();
    {
        Film a = makeFilm();
        Film b = a;
        CHECK(FilmInspector::ok(b));
        CHECK(b.title() == a.title());
        CHECK(Film::liveCount() == before + 2);
    }
    CHECK(Film::liveCount() == before);
}

TEST_CASE("сетери: прийняття коректної і відхилення поганої назви") {
    Film f = makeFilm();
    CHECK(f.setTitle("Zemlia"));
    CHECK(f.title() == "Zemlia");
    CHECK_FALSE(f.setTitle("   "));
    CHECK(f.title() == "Zemlia");
    CHECK(FilmInspector::ok(f));
}

TEST_CASE("межі тривалості й durationText()") {
    Film f = makeFilm();
    CHECK(f.durationText() == "1:37");
    CHECK(f.setDuration(1));
    CHECK(f.setDuration(600));
    CHECK(f.durationText() == "10:00");
    CHECK_FALSE(f.setDuration(0));
    CHECK_FALSE(f.setDuration(601));
    CHECK(f.durationMin() == 600);
}

TEST_CASE("isValidName()") {
    CHECK(Film::isValidName("A"));
    CHECK_FALSE(Film::isValidName(""));
    CHECK_FALSE(Film::isValidName("    "));
    CHECK(Film::isValidName(std::string(100, 'a')));
    CHECK_FALSE(Film::isValidName(std::string(101, 'a')));
}

TEST_CASE("ліцензії: додавання, видача, повернення") {
    Film f = makeFilm();
    CHECK_FALSE(f.addLicenses(0));
    CHECK_FALSE(f.addLicenses(-3));
    CHECK_FALSE(f.issueLicense());
    CHECK(f.addLicenses(1));
    CHECK(f.issueLicense());
    CHECK_FALSE(f.isAvailable());
    CHECK_FALSE(f.issueLicense());
    CHECK(f.returnLicense());
    CHECK_FALSE(f.returnLicense());
    CHECK(f.licensesInUse() == 0);
    CHECK(FilmInspector::ok(f));
}

TEST_CASE("Viewer: усі конструктори дають коректний стан") {
    Viewer v1;
    CHECK(v1.name() == "Невідомий глядач");
    CHECK_FALSE(v1.hasCard());
    Viewer v2{std::string("Olena")};
    CHECK(v2.cardId() == 0);
    Viewer v3{"Petro", 42};
    CHECK(v3.hasCard());
    CHECK(v3.watched() == 0);
    v3.markWatched();
    CHECK(v3.watched() == 1);
    CHECK_THROWS_AS(Viewer("", 1), std::invalid_argument);
    CHECK_THROWS_AS(Viewer("Ivan", -1), std::out_of_range);
}
