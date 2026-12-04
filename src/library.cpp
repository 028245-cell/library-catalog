#include "library.h"

// Повертає вказівники (без володіння) на елементи заданого року.
std::vector<const LibraryItem*> Library::byYear(int year) const {
    std::vector<const LibraryItem*> result;
    for (const auto& item : items_) {
        if (item->year() == year) result.push_back(item.get());
    }
    return result;
}

// ===== ЛР7 крок 4: поліморфне виведення каталогу =====
#include <iostream>

// Кожен елемент сам друкує свій опис - динамічні виклики через вказівник.
void Library::printCatalog() const {
    for (const auto& item : items_) {
        std::cout << item->describe() << " | " << item->viewingMinutes() << " хв | "
                  << item->dailyRent() << " грн/добу\n";
    }
}
