#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <set>
#include <sstream>
#include <vector>

#include "library.h"
#include "money.h"

int main() {
    // Крок 2: арифметика Money
    Money a(25, 50), b(10, 0);
    std::cout << "a + b = " << a + b << ", a - b = " << a - b << ", a * 3 = " << a * 3
              << ", 3 * a = " << 3 * a << ", -a = " << -a << '\n';

    // Крок 3: сортування й множина (останній фільм - дублікат першого)
    std::vector<Film> films = {
        {"Тіні забутих предків", "Сергій Параджанов", 1965, 97},
        {"Земля", "Олександр Довженко", 1930, 75},
        {"Камінний хрест", "Леонід Осика", 1968, 75},
        {"Атлантида", "Валентин Васянович", 2019, 106},
        {"Тіні забутих предків", "Сергій Параджанов", 1965, 97},
    };
    std::sort(films.begin(), films.end());
    std::set<Film> unique(films.begin(), films.end());
    std::cout << "\nВідсортовано за режисером:\n";
    for (const Film& f : films) std::cout << f << '\n';
    std::cout << "У векторі " << films.size() << ", у множині " << unique.size() << '\n';

    // Оренда копії на добу, сума через std::accumulate
    std::vector<Money> rent = {Money(25), Money(15, 50), Money(20), Money(40)};
    std::cout << "Оренда всіх фільмів за добу: "
              << std::accumulate(rent.begin(), rent.end(), Money{}) << '\n';

    // Крок 4: ланцюжок виведення, потім звичайне число
    std::cout << '\n' << films[0] << " - " << rent[3] << '\n' << 42 << '\n';

    // Крок 5: коректний і зіпсований рядки
    Film film;
    std::istringstream good("\"Земля\" \"Олександр Довженко\" 1930 75");
    if (good >> film) std::cout << "\nПрочитано: " << film << '\n';
    std::istringstream bad("\"Атлантида\" \"Валентин Васянович\" рік 106");
    if (!(bad >> film)) std::cout << "Помилка формату, фільм не змінено: " << film << '\n';

    // Крок 6: запис у файл, читання, порівняння
    Library lib;
    for (const Film& f : unique) lib.add(f);
    {
        std::ofstream out("catalog.txt");
        lib.save(out);
    }
    Library restored;
    std::ifstream in("catalog.txt");
    restored.load(in);
    std::cout << "\nФайл catalog.txt:\n";
    restored.save(std::cout);
    bool same = std::equal(lib.films().begin(), lib.films().end(),
                           restored.films().begin(), restored.films().end());
    std::cout << (same ? "каталог відновлено без втрат" : "каталог відрізняється") << '\n';
}
