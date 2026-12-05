#include <filesystem>
#include <iostream>
#include <memory>
#include <string>

#include "CatalogStorage.h"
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
    const std::string medium = readNonEmptyLine(is, os, "носій: ");
    try {
        auto film = std::make_unique<Film>(title, director, year, minutes, id);
        film->setMedium(medium);
        lib.add(std::move(film));
        os << "додано: " << lib.at(lib.size() - 1).describe() << '\n';
    } catch (const InvalidRecord& e) {
        os << "не додано: " << e.what() << '\n';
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

// Пункт 3 і вихід: помилка збереження - повідомлення, а не аварія
void saveCatalog(const CatalogStorage& storage, const Library& lib, const std::string& path) {
    try {
        storage.save(lib, path);
        std::cout << "збережено записів: " << lib.size() << '\n';
    } catch (const StorageError& e) {
        std::cout << e.what() << '\n';
    }
}

// Старт: немає файлу - порожній каталог; пошкоджений файл - причина, порожній
// каталог і без автоматичного перезапису. Повертає, чи зберігати на виході.
bool loadAtStart(const CatalogStorage& storage, Library& lib, const std::string& path) {
    if (!std::filesystem::exists(path)) {
        std::cout << "файл " << path << " не знайдено, починаємо з порожнього каталогу\n";
        return true;
    }
    try {
        storage.load(lib, path);
        std::cout << "завантажено записів: " << lib.size() << '\n';
        return true;
    } catch (const LibraryError& e) {
        std::cout << "файл " << path << " не завантажено: " << e.what() << '\n'
                  << "починаємо з порожнього каталогу, файл автоматично не перезаписується\n";
        return false;
    }
}

int main() {
    const std::string path = "catalog.dat";
    const CatalogStorage storage{};
    Library lib;
    bool saveOnExit = loadAtStart(storage, lib, path);
    try {
        for (;;) {
            std::cout << "\n1 - додати фільм, 2 - показати каталог, 3 - зберегти, q - вихід\n";
            const char choice = readMenuChoice(std::cin, std::cout, "123q");
            if (choice == 'q') {
                break;
            }
            switch (choice) {
            case '1': addFilm(std::cin, std::cout, lib); break;
            case '2': showCatalog(std::cout, lib); break;
            case '3': saveCatalog(storage, lib, path); saveOnExit = true; break; // користувач вирішив сам
            }
        }
    } catch (const InputClosed& e) {
        std::cout << '\n' << e.what() << '\n';
    }
    if (saveOnExit) {
        saveCatalog(storage, lib, path);
    } else {
        std::cout << "пошкоджений файл " << path << " лишився без змін\n";
    }
}
