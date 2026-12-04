#include <iostream>

#include "doc_series.h"
#include "film.h"

int main() {
    Film film{"Земля", "Олександр Довженко", 1930, 75, "F-001"};
    DocSeries series{"D-001", "Таємниці Карпат", 2021, 6};

    // Крок 3: одна функція для обох похідних типів, без приведення
    printCard(film);
    printCard(series);
}
