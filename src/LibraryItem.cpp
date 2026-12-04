#include "LibraryItem.h"

#include <stdexcept>
#include <utility>

namespace {
// Межі інваріанта (перенесено з film.cpp).
constexpr int kMinYear = 1888;
constexpr int kMaxYear = 2026;
constexpr std::size_t kMaxNameLength = 100;
} // namespace

// Поля бази ініціалізуються у списку ініціалізації, далі перевірки.
LibraryItem::LibraryItem(std::string id, std::string title, int year)
    : id_{std::move(id)}, title_{std::move(title)}, year_{year} {
    if (!isValidName(title_)) {
        throw std::invalid_argument("LibraryItem: invalid title");
    }
    if (year_ < kMinYear || year_ > kMaxYear) {
        throw std::out_of_range("LibraryItem: year out of range");
    }
}

bool LibraryItem::setTitle(const std::string& title) {
    if (!isValidName(title)) {
        return false;
    }
    title_ = title;
    return true;
}

bool LibraryItem::isValidName(const std::string& name) {
    if (name.empty() || name.size() > kMaxNameLength) {
        return false;
    }
    // Назва не може складатися лише з пробілів.
    return name.find_first_not_of(' ') != std::string::npos;
}

// ===== ЛР6: картка одиниці фонду =====
#include <iostream>

void printCard(const LibraryItem& item) {
    std::cout << "[" << item.id() << "] " << item.title() << ", " << item.year() << '\n';
}

// ===== ЛР6 крок 5: два перевантаження describe =====
#include <string>

// Назва й рік.
std::string LibraryItem::describe() const {
    return title_ + " (" + std::to_string(year_) + ")";
}

// Те саме, але з лінією заданої ширини зверху.
std::string LibraryItem::describe(int width) const {
    return std::string(width > 0 ? width : 0, '-') + '\n' + describe();
}
