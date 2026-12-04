#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Algorithms.h"
#include "Catalog.h"
#include "film.h"

int main() {
    // Крок 1: шаблонні findIf і countIf для вектора фільмів
    std::vector<Film> films = {
        {"Земля", "Олександр Довженко", 1930, 75, "F-001"},
        {"Тіні забутих предків", "Сергій Параджанов", 1965, 97, "F-002"},
        {"Атлантида", "Валентин Васянович", 2019, 106, "F-003"},
    };
    const Film* found = findIf(films, [](const Film& f) { return f.year() > 1960; });
    std::cout << "Перший після 1960: " << (found ? found->title() : "немає") << '\n';
    std::cout << "Довші за 90 хв: "
              << countIf(films, [](const Film& f) { return f.durationMin() > 90; }) << '\n';

    // Крок 2: той самий шаблон Catalog для трьох незв'язаних типів
    Catalog<int> years;
    years.add(1930);
    years.add(1965);
    Catalog<std::string> genres;
    genres.add("драма");
    genres.add("документальний");
    Catalog<Film> catalogFilms;
    catalogFilms.add(films[0]);
    catalogFilms.add(films[1]);
    std::cout << years.size() << ' ' << genres.size() << ' ' << catalogFilms.size() << '\n';

    // звернення за межі порожнього контейнера
    Catalog<int> emptyCatalog;
    try {
        emptyCatalog.at(5);
    } catch (const std::out_of_range& e) {
        std::cout << "out_of_range: " << e.what() << '\n';
    }

    // Крок 3: місткість під час додавання дев'яти елементів
    Catalog<int> numbers;
    for (int i = 1; i <= 9; ++i) {
        numbers.add(i);
        std::cout << numbers.capacity() << ' ';
    }
    std::cout << '\n';

    // Крок 4: цикл за діапазоном і стандартні алгоритми
    Catalog<int> c;
    for (int v : {5, 1, 4}) { c.add(v); }
    std::sort(c.begin(), c.end());
    for (const auto& v : c) { std::cout << v << ' '; }
    std::cout << '\n';
    std::cout << "Більших за 2: "
              << std::count_if(c.begin(), c.end(), [](int v) { return v > 2; }) << '\n';
}
