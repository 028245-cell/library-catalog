#include <iostream>
#include <memory>

#include "doc_series.h"
#include "film.h"
#include "library.h"
#include "loan.h"

int main() {
    Film film{"Земля", "Олександр Довженко", 1930, 75, "F-001"};
    DocSeries series{"D-001", "Таємниці Карпат", 2021, 6};

    // Крок 3: одна функція для обох похідних типів, без приведення
    printCard(film);
    printCard(series);

    // Крок 4: каталог зберігає різнорідні елементи через unique_ptr на базу
    Library lib;
    lib.add(std::make_unique<Film>("Атлантида", "Валентин Васянович", 2019, 106, "F-002"));
    lib.add(std::make_unique<DocSeries>("D-002", "Земля козаків", 2019, 4));
    std::cout << "У каталозі " << lib.size() << ", за 2019 рік: " << lib.byYear(2019).size()
              << '\n';

    // Крок 5: приховування імен
    std::cout << film.describe() << '\n';
    std::cout << film.describe(40) << '\n';

    // Крок 6: видача - композиція, Loan нічого не успадковує
    Loan loan{42, film, "2026-12-04", "2026-12-18"};
    std::cout << "Абонемент " << loan.viewerCard() << ": " << loan.item().title() << " до "
              << loan.due() << '\n';
}
