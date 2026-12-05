#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include <sstream>
#include <string>
#include <vector>

#include "Errors.h"
#include "InputUtils.h"
#include "doc_series.h"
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

TEST_CASE("operator>> на зіпсованому рядку ставить failbit і не змінює фільм") {
    Film f("Земля", "Олександр Довженко", 1930, 75, "F-001");
    std::istringstream in("\"F-003\" \"Атлантида\" \"Валентин Васянович\" рік 106");
    in >> f;
    CHECK(in.fail());
    checkSame(f, Film("Земля", "Олександр Довженко", 1930, 75, "F-001"));
}

TEST_CASE("operator>> відхиляє рік поза межами: failbit, фільм не змінено") {
    Film f("Земля", "Олександр Довженко", 1930, 75, "F-001");
    std::istringstream in("\"F-009\" \"Додому\" \"Наріман Алієв\" 2091 96");
    in >> f;
    CHECK(in.fail());
    CHECK(f.id() == "F-001");
    CHECK(f.year() == 1930);
}

TEST_CASE("вивід одного фільму не містить кінця рядка") {
    std::ostringstream out;
    out << Film("Земля", "Олександр Довженко", 1930, 75, "F-001");
    CHECK(out.str() == "\"F-001\" \"Земля\" \"Олександр Довженко\" 1930 75");
    CHECK(out.str().find('\n') == std::string::npos);
}

TEST_CASE("operator<< не змінює прапорців потоку") {
    std::ostringstream out;
    const auto flags = out.flags();
    const auto precision = out.precision();
    out << Film("Земля", "Олександр Довженко", 1930, 75, "F-001");
    CHECK(out.flags() == flags);
    CHECK(out.precision() == precision);
}

TEST_CASE("readInt відкидає abc, 12.5 і число поза діапазоном, потім повертає коректне") {
    std::istringstream in("abc\n12.5\n999\n1907\n");
    std::ostringstream out;
    CHECK(readInt(in, out, "рік: ", 1450, 2100) == 1907);
    CHECK(out.str().find("потрібне ціле число\n") != std::string::npos);
    CHECK(out.str().find("зайві символи після числа: .5") != std::string::npos);
    CHECK(out.str().find("число має бути від 1450 до 2100") != std::string::npos);
}

TEST_CASE("readInt на порожньому потоці повідомляє про кінець вводу") {
    std::istringstream in("");
    std::ostringstream out;
    CHECK_THROWS_AS(readInt(in, out, "рік: ", 1450, 2100), InputClosed);
}

TEST_CASE("readNonEmptyLine пропускає порожній рядок, readMenuChoice - зайвий пункт") {
    std::istringstream in("\nЗемля\n999\n2\n");
    std::ostringstream out;
    CHECK(readNonEmptyLine(in, out, "назва: ") == "Земля");
    CHECK(readMenuChoice(in, out, "12q") == '2');
    CHECK(out.str().find("рядок не може бути порожнім") != std::string::npos);
    CHECK(out.str().find("немає такого пункту: \"999\"") != std::string::npos);
}

TEST_CASE("readDouble після слова приймає дробове число") {
    std::istringstream in("ціна\n12.5\n");
    std::ostringstream out;
    CHECK(readDouble(in, out, "ціна: ") == doctest::Approx(12.5));
    CHECK(out.str().find("потрібне число") != std::string::npos);
}

TEST_CASE("parseRecord приймає коректний запис і відхиляє зайвий текст після року") {
    Film f;
    std::string reason;
    CHECK(parseRecord("F-001;Земля;Олександр Довженко;1930;75", f, reason));
    CHECK(f.id() == "F-001");
    CHECK(f.durationMin() == 75);
    CHECK_FALSE(parseRecord("F-006;Відблиск;Валентин Васянович;2021рік;125", f, reason));
    CHECK(reason == "рік не є цілим числом: 2021рік");
    CHECK(f.id() == "F-001");
}

TEST_CASE("parseRecord відхиляє неповний запис і рік поза межами") {
    Film f;
    std::string reason;
    CHECK_FALSE(parseRecord("F-004;Арсенал;Олександр Довженко;1929", f, reason));
    CHECK(reason == "бракує полів");
    CHECK_FALSE(parseRecord("F-009;Додому;Наріман Алієв;2091;96", f, reason));
    CHECK(reason == "рік поза межами: 2091");
}

TEST_CASE("DocSeries: вивід і ввід взаємно обернені, нуль епізодів дає failbit") {
    const DocSeries original{"D-001", "Таємниці Карпат", 2021, 6};
    std::ostringstream out;
    out << original;
    std::istringstream in(out.str() + "\n\"D-002\" \"Земля козаків\" 2019 0");
    DocSeries restored{"D-000", "Сезон", 2020, 1};
    CHECK(static_cast<bool>(in >> restored));
    CHECK(restored.id() == "D-001");
    CHECK(restored.title() == "Таємниці Карпат");
    CHECK(restored.year() == 2021);
    CHECK(restored.episodes() == 6);
    in >> restored;
    CHECK(in.fail());
    CHECK(restored.id() == "D-001");
}
