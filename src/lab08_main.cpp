#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Algorithms.h"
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
}
