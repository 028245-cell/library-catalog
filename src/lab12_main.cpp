#include <iostream>
#include <memory>

#include "CatalogStorage.h"
#include "film.h"
#include "library.h"

// Крок 4: каталог із семи фільмів у catalog.dat
int main() {
    Library lib;
    lib.add(std::make_unique<Film>("Земля", "Олександр Довженко", 1930, 75, "F-001"));
    lib.add(std::make_unique<Film>("Тіні забутих предків", "Сергій Параджанов", 1965, 97, "F-002"));
    lib.add(std::make_unique<Film>("Атлантида", "Валентин Васянович", 2019, 106, "F-003"));
    lib.add(std::make_unique<Film>("Арсенал", "Олександр Довженко", 1929, 70, "F-004"));
    lib.add(std::make_unique<Film>("Кіборги", "Ахтем Сеітаблаєв", 2017, 113, "F-005"));
    lib.add(std::make_unique<Film>("Відблиск", "Валентин Васянович", 2021, 125, "F-006"));
    lib.add(std::make_unique<Film>("Мої думки тихі", "Антоніо Лукіч", 2019, 104, "F-007"));
    CatalogStorage{}.save(lib, "catalog.dat");
    std::cout << "збережено записів: " << lib.size() << '\n';
}
