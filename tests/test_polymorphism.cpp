#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include <memory>
#include <string>
#include <typeinfo>

#include "doc_series.h"
#include "film.h"
#include "library.h"

// Третій різновид носія лише для тестів: рахує свої деструктори.
static int gTrailerDtors = 0;
class Trailer final : public LibraryItem {
public:
    Trailer() : LibraryItem{"T-001", "Трейлер", 2026} {}
    ~Trailer() override { ++gTrailerDtors; }
    std::string describe() const override { return "трейлер"; }
    int viewingMinutes() const override { return 2; }
    double dailyRent() const override { return 1.0; }
    Trailer* clone() const override { return new Trailer(*this); }
    void serialize(std::ostream&) const override {}
    void deserialize(std::istream&) override {}
    std::uint16_t typeTag() const override { return 0; }
};

TEST_CASE("виклик через unique_ptr<LibraryItem> повертає значення нащадка") {
    std::unique_ptr<LibraryItem> p =
        std::make_unique<Film>("Земля", "Олександр Довженко", 1930, 75);
    CHECK(p->describe() == "Земля (1930), реж. Олександр Довженко");
    CHECK(p->viewingMinutes() == 75);
}

TEST_CASE("два різні нащадки дають різну тривалість і ціну") {
    std::unique_ptr<LibraryItem> f =
        std::make_unique<Film>("Земля", "Олександр Довженко", 1930, 75);
    std::unique_ptr<LibraryItem> s = std::make_unique<DocSeries>("D-001", "Таємниці Карпат", 2021, 6);
    CHECK(f->viewingMinutes() == 75);
    CHECK(s->viewingMinutes() == 270);
    CHECK(f->dailyRent() != s->dailyRent());
}

TEST_CASE("сума оренди по каталогу з трьох елементів") {
    Library lib;
    lib.add(std::make_unique<Film>("Атлантида", "Валентин Васянович", 2019, 106));
    lib.add(std::make_unique<DocSeries>("D-002", "Земля козаків", 2019, 4));
    lib.add(std::make_unique<Film>("Земля", "Олександр Довженко", 1930, 75));
    CHECK(lib.totalDailyRent() == doctest::Approx(25.0 + 16.0 + 25.0));
}

TEST_CASE("фільтр за предикатом повертає правильну кількість описів") {
    Library lib;
    lib.add(std::make_unique<Film>("Атлантида", "Валентин Васянович", 2019, 106));
    lib.add(std::make_unique<DocSeries>("D-002", "Земля козаків", 2019, 4));
    lib.add(std::make_unique<Film>("Земля", "Олександр Довженко", 1930, 75));
    const auto longer = lib.filter([](const LibraryItem& i) { return i.viewingMinutes() > 100; });
    REQUIRE(longer.size() == 2);
    CHECK(longer[1] == "Земля козаків (2019), сезон, 4 еп.");
}

TEST_CASE("clone() створює об'єкт того самого динамічного типу") {
    std::unique_ptr<LibraryItem> s = std::make_unique<DocSeries>("D-001", "Таємниці Карпат", 2021, 6);
    std::unique_ptr<LibraryItem> copy{s->clone()};
    CHECK(typeid(*copy) == typeid(DocSeries));
    CHECK(copy->describe() == s->describe());
}

TEST_CASE("знищення каталогу викликає деструктори всіх елементів") {
    gTrailerDtors = 0;
    {
        Library lib;
        lib.add(std::make_unique<Trailer>());
        lib.add(std::make_unique<Trailer>());
        lib.add(std::make_unique<Trailer>());
    }
    CHECK(gTrailerDtors == 3);
}

TEST_CASE("новий різновид працює з наявними операціями каталогу") {
    Library lib;
    lib.add(std::make_unique<Film>("Земля", "Олександр Довженко", 1930, 75));
    lib.add(std::make_unique<Trailer>());
    CHECK(lib.totalDailyRent() == doctest::Approx(26.0));
    CHECK(lib.longestViewing()->describe() == "Земля (1930), реж. Олександр Довженко");
    CHECK(lib.filter([](const LibraryItem& i) { return i.viewingMinutes() < 10; }).size() == 1);
}
