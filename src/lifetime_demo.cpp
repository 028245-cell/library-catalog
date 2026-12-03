#include "film.h"

#include <iostream>
#include <memory>
#include <vector>

// Глобальний об'єкт: створюється до main, знищується після main.
static Film gStatic{"Статичний", "", 1900, 90};

// Локальний static: створюється при першому виклику функції.
const Film& favourite() {
    static Film fav{"Улюблений", "", 1965, 97};
    return fav;
}

int main() {
    std::clog << "--- початок main ---\n";
    Film onStack{"Автоматичний", "", 2020, 100};
    {
        Film inner{"Вкладений", "", 2021, 100};
    }
    favourite();
    favourite(); // другий виклик: об'єкт уже є, нового ctor немає
    auto leaked = std::make_unique<Film>("Забутий", "", 2022, 100);
    std::clog << "new: " << leaked->title() << '\n';
    auto owned = std::make_unique<Film>("Керований", "", 2023, 100);
    std::vector<Film> shelf;
    shelf.reserve(2);
    shelf.emplace_back("У векторі", "", 2024, 100);
    std::clog << "--- кінець main ---\n";
    return 0;
}
