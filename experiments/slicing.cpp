// ЛР7 крок 6, дослід 1: зрізання при передаванні за значенням.
// Не входить до збірки. Поки LibraryItem абстрактний, навмисно не компілюється.
#include <iostream>

#include "film.h"

// Параметр - база за значенням: копіюється лише частина LibraryItem.
void takeByValue(LibraryItem base) {
    std::cout << "takeByValue: " << base.describe() << '\n';
}

int main() {
    Film film{"Земля", "Олександр Довженко", 1930, 75, "F-001"};
    std::cout << "film.describe(): " << film.describe() << '\n';
    takeByValue(film);
}
