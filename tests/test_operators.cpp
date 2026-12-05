#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include <algorithm>
#include <sstream>
#include <vector>

#include "film.h"
#include "money.h"

static Film land() { return Film{"Земля", "Олександр Довженко", 1930, 75}; }

TEST_CASE("додавання сум комутативне") {
    Money a(10, 50), b(3, 25);
    CHECK(a + b == b + a);
}

TEST_CASE("a + b збігається з a += b") {
    Money a(10, 50), b(3, 25), t = a;
    t += b;
    CHECK(a + b == t);
}

TEST_CASE("== рефлексивне") {
    Film f = land();
    CHECK(f == f);
}

TEST_CASE("== симетричне") {
    Film f = land(), g = land();
    CHECK(f == g);
    CHECK(g == f);
}

TEST_CASE("< антисиметричне й строге") {
    Film f = land(), g{"Атлантида", "Валентин Васянович", 2019, 106};
    CHECK(g < f);
    CHECK_FALSE(f < g);
    CHECK_FALSE(f < f);
}

TEST_CASE("sort без компаратора впорядковує суми") {
    std::vector<Money> v{Money(3), Money(1), Money(2)};
    std::sort(v.begin(), v.end());
    CHECK(v == std::vector<Money>{Money(1), Money(2), Money(3)});
}

TEST_CASE("<< дає очікуваний рядок і не псує потік") {
    std::ostringstream os;
    os << land() << ' ' << Money(5, 7) << ' ' << 42;
    CHECK(os.str() == "\"F-000\" \"Земля\" \"Олександр Довженко\" 1930 75 5.07 42");
}

TEST_CASE(">> читає коректний рядок") {
    std::istringstream in("\"F-000\" \"Земля\" \"Олександр Довженко\" 1930 75 15.50");
    Film f;
    Money m;
    CHECK(static_cast<bool>(in >> f >> m));
    CHECK(f == land());
    CHECK(m == Money(15, 50));
}

TEST_CASE(">> на зіпсованому рядку ставить failbit і не змінює фільм") {
    std::istringstream in("\"F-003\" \"Атлантида\" \"Валентин Васянович\" рік 106");
    Film f = land();
    in >> f;
    CHECK(in.fail());
    CHECK(f == land());
}
