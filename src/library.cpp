#include "library.h"

// Повертає вказівники (без володіння) на елементи заданого року.
std::vector<const LibraryItem*> Library::byYear(int year) const {
    std::vector<const LibraryItem*> result;
    for (const auto& item : items_) {
        if (item->year() == year) result.push_back(item.get());
    }
    return result;
}
