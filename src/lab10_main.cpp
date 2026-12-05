#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "Errors.h"
#include "film.h"
#include "library.h"

// Рядок файлу каталогу: код "Назва" "Режисер" рік хвилини
std::unique_ptr<Film> parseFilm(const std::string& line, int number) {
    std::istringstream in(line);
    std::string id, title, director;
    int year = 0, minutes = 0;
    if (!(in >> id >> std::quoted(title) >> std::quoted(director) >> year >> minutes)) {
        throw StorageError(number, line);
    }
    return std::make_unique<Film>(title, director, year, minutes, id); // InvalidRecord, якщо поле погане
}

// Прикладний рівень: зіпсований запис пропускаємо, рахуємо й ідемо далі
void loadCatalog(std::istream& in, Library& lib) {
    std::string line;
    int total = 0, loaded = 0;
    while (std::getline(in, line)) {
        ++total;
        try {
            lib.add(parseFilm(line, total));
            ++loaded;
        } catch (const LibraryError& e) {
            std::cout << "пропущено: " << e.what() << '\n';
        }
    }
    std::cout << "завантажено " << loaded << " із " << total << '\n';
}

int main() {
    Library lib;
    // Верхній рівень: усе, що не оброблено нижче, повідомляємо користувачеві
    try {
        loadCatalog(std::cin, lib);
        std::cout << "F-010: " << lib.getById("F-010").describe() << '\n';
        std::cout << lib.getById("F-004").describe() << '\n'; // F-004 не завантажено
    } catch (const FilmNotFound& e) {
        std::cout << "немає фільму з кодом " << e.id() << '\n';
    } catch (const InvalidRecord& e) {
        std::cout << "некоректне поле " << e.field() << '\n';
    } catch (const StorageError& e) {
        std::cout << "пошкоджено рядок " << e.line() << '\n';
    } catch (const DuplicateId& e) {
        std::cout << "повторний код " << e.id() << '\n';
    } catch (const LibraryError& e) {
        std::cout << "збій каталогу: " << e.what() << '\n';
    } catch (const std::exception& e) {
        std::cout << "помилка: " << e.what() << '\n';
    } catch (...) {
        std::cout << "невідома помилка\n";
    }

    // Крок 5: партія, останній запис якої - дублікат
    const std::size_t before = lib.size();
    const std::vector<Film> batch{Film("Хайтарма", "Ахтем Сеітаблаєв", 2013, 99, "F-011"),
                                  Film("Земля", "Олександр Довженко", 1930, 75, "F-001")};
    try {
        lib.importBatch(batch);
    } catch (const DuplicateId& e) {
        std::cout << "партію не імпортовано, повторний код " << e.id() << '\n';
    }
    std::cout << "розмір до імпорту " << before << ", після " << lib.size() << '\n';
}
