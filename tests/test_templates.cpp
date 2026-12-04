#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "Algorithms.h"
#include "Catalog.h"
#include "film.h"

TEST_CASE("додавання й розмір для int, std::string і Film") {
    Catalog<int> a;
    Catalog<std::string> b;
    Catalog<Film> c;
    a.add(1);
    b.add("драма");
    c.add(Film{"Земля", "Олександр Довженко", 1930, 75});
    CHECK(a.size() == 1);
    CHECK(b.size() == 1);
    CHECK(c.size() == 1);
    CHECK(c.at(0).title() == "Земля");
    CHECK_THROWS_AS(a.at(5), std::out_of_range);
}

TEST_CASE("місткість росте подвоєнням") {
    Catalog<int> c;
    CHECK(c.capacity() == 0);
    for (int i = 1; i <= 4; ++i) c.add(i);
    CHECK(c.capacity() == 4);
    c.add(5);
    CHECK(c.capacity() == 8);
    for (int i = 6; i <= 9; ++i) c.add(i);
    CHECK(c.capacity() == 16);
}

TEST_CASE("копія не залежить від оригіналу") {
    Catalog<std::string> a;
    a.add("драма");
    Catalog<std::string> b = a;
    b.add("комедія");
    CHECK(a.size() == 1);
    CHECK(b.size() == 2);
    a = b;
    CHECK(a.size() == 2);
    CHECK(a.at(1) == "комедія");
}

TEST_CASE("після переміщення джерело порожнє") {
    Catalog<int> a;
    a.add(1);
    a.add(2);
    Catalog<int> b = std::move(a);
    CHECK(b.size() == 2);
    CHECK(a.empty());
    CHECK(a.capacity() == 0);
}

TEST_CASE("цикл за діапазоном обходить усі елементи") {
    Catalog<int> c;
    for (int v : {5, 1, 4}) c.add(v);
    int sum = 0;
    for (const auto& v : c) sum += v;
    CHECK(sum == 10);
}

TEST_CASE("findIf повертає nullptr, якщо нічого не знайдено") {
    Catalog<int> c;
    c.add(1);
    c.add(2);
    CHECK(findIf(c, [](int v) { return v > 10; }) == nullptr);
}

TEST_CASE("reduce на порожньому контейнері повертає початкове значення") {
    Catalog<int> c;
    CHECK(reduce(c, 42, [](int acc, int v) { return acc + v; }) == 42);
}

TEST_CASE("для Catalog<bool> вибирається спеціалізація printAll") {
    Catalog<int> numbers;
    numbers.add(1);
    numbers.add(0);
    Catalog<bool> flags;
    flags.add(true);
    flags.add(false);
    std::ostringstream general, special;
    printAll(numbers, general);
    printAll(flags, special);
    CHECK(general.str() == "1, 0\n");
    CHECK(special.str() == "так, ні\n");
}
