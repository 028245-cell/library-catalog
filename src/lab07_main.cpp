#include <iostream>

#include "doc_series.h"
#include "film.h"

int main() {
    // Крок 2: по одному об'єкту кожного класу, виклики напряму
    Film film{"Земля", "Олександр Довженко", 1930, 75, "F-001"};
    DocSeries series{"D-001", "Таємниці Карпат", 2021, 6};
    std::cout << film.describe() << " | " << film.viewingMinutes() << " хв | "
              << film.dailyRent() << " грн/добу\n";
    std::cout << series.describe() << " | " << series.viewingMinutes() << " хв | "
              << series.dailyRent() << " грн/добу\n";
}
