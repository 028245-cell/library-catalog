#include <fstream>
#include <iostream>
#include <memory>
#include <string>

#include "Errors.h"
#include "InputUtils.h"
#include "film.h"
#include "library.h"

// Пункт 1: новий фільм, кожне поле окремим рядком
void addFilm(std::istream& is, std::ostream& os, Library& lib) {
    const std::string id = readNonEmptyLine(is, os, "код: ");
    const std::string title = readNonEmptyLine(is, os, "назва: ");
    const std::string director = readNonEmptyLine(is, os, "режисер: ");
    const int year = readInt(is, os, "рік: ", 1888, 2026);
    const int minutes = readInt(is, os, "тривалість, хв: ", 1, 600);
    try {
        lib.add(std::make_unique<Film>(title, director, year, minutes, id));
        os << "додано: " << lib.at(lib.size() - 1).describe() << '\n';
    } catch (const InvalidRecord& e) {
        os << "не додано: " << e.what() << '\n'; // наприклад, назва довша за 100 символів
    }
}

// Пункт 2: весь каталог
void showCatalog(std::ostream& os, const Library& lib) {
    if (lib.size() == 0) {
        os << "каталог порожній\n";
    }
    for (const auto& item : lib) {
        os << item->describe() << '\n';
    }
}

// Записи з потоку, по одному в рядку. Зіпсований рядок не зупиняє
// завантаження: друкуємо його номер і причину, рахуємо прийняті й відхилені.
void loadRecords(std::istream& in, std::ostream& os, Library& lib) {
    std::string line, reason;
    int number = 0, accepted = 0, rejected = 0;
    while (std::getline(in, line)) {
        ++number;
        Film film;
        if (parseRecord(line, film, reason)) {
            lib.add(std::make_unique<Film>(film));
            ++accepted;
        } else {
            os << "рядок " << number << ": " << reason << '\n';
            ++rejected;
        }
    }
    os << "прийнято " << accepted << ", відхилено " << rejected << '\n';
}

// Пункт 3: ім'я файлу з клавіатури, далі loadRecords
void loadFile(std::istream& is, std::ostream& os, Library& lib) {
    const std::string name = readNonEmptyLine(is, os, "файл: ");
    std::ifstream in(name);
    if (!in) {
        os << "не вдалося відкрити файл " << name << '\n';
        return;
    }
    loadRecords(in, os, lib);
}

// Меню: усе читається цілими рядками через InputUtils, тож хвостів у буфері не лишається.
// Кінець вхідного потоку (Ctrl+D) - не аварія: друкуємо підсумок і виходимо.
int main() {
    Library lib;
    try {
        for (;;) {
            std::cout << "\n1 - додати фільм, 2 - показати каталог, 3 - завантажити з файлу, q - вихід\n";
            const char choice = readMenuChoice(std::cin, std::cout, "123q");
            if (choice == 'q') {
                break;
            }
            switch (choice) {
            case '1': addFilm(std::cin, std::cout, lib); break;
            case '2': showCatalog(std::cout, lib); break;
            case '3': loadFile(std::cin, std::cout, lib); break;
            }
        }
    } catch (const InputClosed& e) {
        std::cout << '\n' << e.what() << '\n';
    }
    std::cout << "у каталозі записів: " << lib.size() << '\n';
}
