#include "LibraryItem.h"
#include "Errors.h"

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
        throw InvalidRecord("назва", title_);
    }
    if (year_ < kMinYear || year_ > kMaxYear) {
        throw InvalidRecord("рік", std::to_string(year_));
    }
}

void LibraryItem::setTitle(const std::string& title) {
    if (!isValidName(title)) {
        throw InvalidRecord("назва", title);
    }
    title_ = title;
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

// Те саме, але з лінією заданої ширини зверху.
std::string LibraryItem::describe(int width) const {
    return std::string(width > 0 ? width : 0, '-') + '\n' + describe();
}

// ===== ЛР12: фабрика за тегом типу =====
#include "doc_series.h"
#include "film.h"

std::unique_ptr<LibraryItem> makeItem(std::uint16_t tag) {
    switch (tag) {
    case kFilmTag: return std::make_unique<Film>();
    case kDocSeriesTag: return std::make_unique<DocSeries>("D-000", "Без назви", kMinYear, 1);
    }
    throw StorageError("невідомий тег типу: " + std::to_string(tag));
}
