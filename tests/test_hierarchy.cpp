#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include <memory>
#include <string>

#include "doc_series.h"
#include "film.h"
#include "library.h"

// Функція, що очікує посилання на базу.
static std::string titleOf(const LibraryItem& item) { return item.title(); }

TEST_CASE("похідний об'єкт приймається функцією, що чекає const LibraryItem&") {
    Film f{"Земля", "Олександр Довженко", 1930, 75, "F-001"};
    DocSeries s{"D-001", "Таємниці Карпат", 2021, 6};
    CHECK(titleOf(f) == "Земля");
    CHECK(titleOf(s) == "Таємниці Карпат");
}

TEST_CASE("геттери бази повертають значення з конструктора похідного класу") {
    DocSeries s{"D-001", "Таємниці Карпат", 2021, 6};
    CHECK(s.id() == "D-001");
    CHECK(s.title() == "Таємниці Карпат");
    CHECK(s.year() == 2021);
    CHECK(s.episodes() == 6);
}

TEST_CASE("Library зберігає різні динамічні типи в порядку додавання") {
    Library lib;
    lib.add(std::make_unique<Film>("Земля", "Олександр Довженко", 1930, 75, "F-001"));
    lib.add(std::make_unique<DocSeries>("D-001", "Таємниці Карпат", 2021, 6));
    REQUIRE(lib.size() == 2);
    CHECK(dynamic_cast<const Film*>(&lib.at(0)) != nullptr);
    CHECK(dynamic_cast<const DocSeries*>(&lib.at(1)) != nullptr);
    CHECK(lib.at(0).id() == "F-001");
    CHECK(lib.at(1).id() == "D-001");
}

TEST_CASE("видалення каталогу звільняє всі елементи") {
    const int before = Film::liveCount();
    {
        Library lib;
        lib.add(std::make_unique<Film>("Земля", "Олександр Довженко", 1930, 75));
        lib.add(std::make_unique<Film>("Атлантида", "Валентин Васянович", 2019, 106));
        CHECK(Film::liveCount() == before + 2);
    }
    CHECK(Film::liveCount() == before);
}

TEST_CASE("using повернув обидва перевантаження describe") {
    Film f{"Земля", "Олександр Довженко", 1930, 75};
    CHECK(f.describe() == "Земля (1930), реж. Олександр Довженко");
    CHECK(f.describe(5) == "-----\nЗемля (1930), реж. Олександр Довженко"); // ЛР7: describe() віртуальний
}

TEST_CASE("вибірка за роком однакова для фільму й серіалу") {
    Library lib;
    lib.add(std::make_unique<Film>("Атлантида", "Валентин Васянович", 2019, 106));
    lib.add(std::make_unique<DocSeries>("D-002", "Земля козаків", 2019, 4));
    lib.add(std::make_unique<Film>("Земля", "Олександр Довженко", 1930, 75));
    const auto found = lib.byYear(2019);
    REQUIRE(found.size() == 2);
    CHECK(found[0]->title() == "Атлантида");
    CHECK(found[1]->title() == "Земля козаків");
}
