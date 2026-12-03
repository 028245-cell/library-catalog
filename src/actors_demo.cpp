#include "film.h"

#include <iostream>
#include <vector>

int main() {
    std::vector<Film> catalog;
    catalog.reserve(2);
    catalog.emplace_back("Тіні забутих предків", "Сергій Параджанов", 1965, 97);
    catalog.emplace_back("Земля", "Олександр Довженко", 1930, 75);
    catalog[0].addActor("Іван Миколайчук");
    catalog[1].addActor("Семен Свашенко");

    std::vector<Film> copy = catalog; // копія всього каталогу
    catalog[0].addActor("Лариса Кадочникова"); // змінюємо оригінал

    std::cout << "оригінал: " << catalog[0].actors().size() << '\n';
    std::cout << "копія: " << copy[0].actors().size() << '\n';
    return 0;
}
