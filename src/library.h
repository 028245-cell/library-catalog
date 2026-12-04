#pragma once
#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "LibraryItem.h"

// Каталог фільмотеки (ЛР6, ЛР7): різнорідні одиниці фонду в одному контейнері.
// Каталог володіє елементами через std::unique_ptr на базу.
class Library {
public:
    void add(std::unique_ptr<LibraryItem> item) { items_.push_back(std::move(item)); }
    std::size_t size() const { return items_.size(); }
    void clear() { items_.clear(); } // ЛР7 крок 8: знищує всі елементи
    const LibraryItem& at(std::size_t i) const { return *items_.at(i); }

    // Вибірка за роком через спільний інтерфейс бази.
    std::vector<const LibraryItem*> byYear(int year) const;

    // ЛР7 крок 4: виведення всього каталогу одним циклом, без if за типом.
    void printCatalog() const;

    // ЛР7 крок 5: операції лише через інтерфейс, без імен конкретних класів.
    double totalDailyRent() const;              // сума оренди за добу
    const LibraryItem* longestViewing() const;  // найдовший перегляд, nullptr якщо порожньо
    std::vector<std::string> filter(const std::function<bool(const LibraryItem&)>& pred) const;

private:
    std::vector<std::unique_ptr<LibraryItem>> items_;
};
