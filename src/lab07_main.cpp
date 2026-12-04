#include <iostream>
#include <memory>

#include "doc_series.h"
#include "film.h"
#include "library.h"

// Крок 3: одна функція для всіх носіїв, параметр - посилання на базу
void printItem(const LibraryItem& item) {
    std::cout << item.describe() << " | хв: " << item.viewingMinutes() << '\n';
}

int main() {
    // Крок 2: по одному об'єкту кожного класу, виклики напряму
    Film film{"Земля", "Олександр Довженко", 1930, 75, "F-001"};
    DocSeries series{"D-001", "Таємниці Карпат", 2021, 6};
    std::cout << film.describe() << " | " << film.viewingMinutes() << " хв | "
              << film.dailyRent() << " грн/добу\n";
    std::cout << series.describe() << " | " << series.viewingMinutes() << " хв | "
              << series.dailyRent() << " грн/добу\n";

    // Крок 3: динамічне зв'язування через посилання
    printItem(film);   // виконається Film::describe
    printItem(series); // виконається DocSeries::describe

    // Крок 4: каталог із розумними вказівниками, один цикл без if за типом
    Library lib;
    lib.add(std::make_unique<Film>("Атлантида", "Валентин Васянович", 2019, 106, "F-002"));
    lib.add(std::make_unique<DocSeries>("D-002", "Земля козаків", 2019, 4));
    lib.add(std::make_unique<Film>("Тіні забутих предків", "Сергій Параджанов", 1965, 97, "F-003"));
    std::cout << "\nКаталог:\n";
    lib.printCatalog();
}
