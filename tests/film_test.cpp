// Тести класу Film (лабораторна робота 2).
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include <string>

#include "film.h"

// Друг класу Film: дає тестам доступ до приватного checkInvariant().
class FilmInspector {
public:
    static bool ok(const Film& f) { return f.checkInvariant(); }
};

// Коректний фільм для більшості тестів.
static Film makeFilm() {
    Film f;
    f.setTitle("Tini zabutykh predkiv");
    f.setDirector("Serhii Paradzhanov");
    f.setYear(1965);
    f.setDuration(97);
    return f;
}

TEST_CASE("1. new film: default values, invariant not yet met") {
    Film f;
    CHECK(f.title().empty());
    CHECK(f.year() == 1888);
    CHECK(f.durationMin() == 1);
    CHECK(f.totalLicenses() == 0);
    CHECK(f.availableLicenses() == 0);
    CHECK_FALSE(FilmInspector::ok(f)); // назви ще немає
}

TEST_CASE("2. valid title is accepted") {
    Film f;
    CHECK(f.setTitle("Zemlia"));
    CHECK(f.title() == "Zemlia");
    CHECK(FilmInspector::ok(f));
}

TEST_CASE("3. invalid title is rejected, state unchanged") {
    Film f = makeFilm();
    CHECK_FALSE(f.setTitle(""));
    CHECK_FALSE(f.setTitle("   "));
    CHECK_FALSE(f.setTitle(std::string(101, 'a')));
    CHECK(f.title() == "Tini zabutykh predkiv");
    CHECK(FilmInspector::ok(f));
}

TEST_CASE("4. rejected year keeps previous year") {
    Film f = makeFilm();
    CHECK_FALSE(f.setYear(1800));
    CHECK_FALSE(f.setYear(2027));
    CHECK(f.year() == 1965);
    CHECK(f.setYear(1888));
    CHECK(f.year() == 1888);
}

TEST_CASE("5. duration limits and text form") {
    Film f = makeFilm();
    CHECK_FALSE(f.setDuration(0));
    CHECK_FALSE(f.setDuration(601));
    CHECK(f.durationMin() == 97);
    CHECK(f.durationText() == "1:37");
    CHECK(f.setDuration(60));
    CHECK(f.durationText() == "1:00");
}

TEST_CASE("6. addLicenses rejects n <= 0") {
    Film f = makeFilm();
    CHECK_FALSE(f.addLicenses(0));
    CHECK_FALSE(f.addLicenses(-3));
    CHECK(f.totalLicenses() == 0);
    CHECK(f.addLicenses(3));
    CHECK(f.totalLicenses() == 3);
    CHECK(f.availableLicenses() == 3);
}

TEST_CASE("7. cannot issue a license when there are none") {
    Film f = makeFilm();
    CHECK_FALSE(f.isAvailable());
    CHECK_FALSE(f.issueLicense());
    CHECK(f.availableLicenses() == 0);
    CHECK(FilmInspector::ok(f));
}

TEST_CASE("8. issuing the last license") {
    Film f = makeFilm();
    f.addLicenses(1);
    CHECK(f.issueLicense());
    CHECK(f.availableLicenses() == 0);
    CHECK(f.licensesInUse() == 1);
    CHECK_FALSE(f.isAvailable());
    CHECK(FilmInspector::ok(f));
}

TEST_CASE("9. cannot return more licenses than were issued") {
    Film f = makeFilm();
    f.addLicenses(2);
    CHECK_FALSE(f.returnLicense()); // нічого не видано
    CHECK(f.issueLicense());
    CHECK(f.returnLicense());
    CHECK_FALSE(f.returnLicense());
    CHECK(f.availableLicenses() == 2);
    CHECK(FilmInspector::ok(f));
}

TEST_CASE("10. static isValidName checks the format") {
    CHECK(Film::isValidName("Kobzar"));
    CHECK(Film::isValidName(" A "));
    CHECK_FALSE(Film::isValidName(""));
    CHECK_FALSE(Film::isValidName("    "));
    CHECK(Film::isValidName(std::string(100, 'x')));
    CHECK_FALSE(Film::isValidName(std::string(101, 'x')));
}

TEST_CASE("11. long sequence of calls keeps the invariant") {
    Film f = makeFilm();
    f.addLicenses(3);
    for (int i = 0; i < 5; ++i) {
        f.issueLicense();
    }
    f.returnLicense();
    f.setYear(1500);
    f.setDuration(-10);
    f.addLicenses(-1);
    CHECK(f.licensesInUse() == 2);
    CHECK(FilmInspector::ok(f));
}
