#include "doc_series.h"
#include "Errors.h"

#include <utility>

// Спершу база LibraryItem (id, назва, рік), потім власне поле episodes_.
DocSeries::DocSeries(std::string id, std::string title, int year, int episodes)
    : LibraryItem{std::move(id), std::move(title), year}, episodes_{episodes} {
    if (episodes_ < 1) {
        throw InvalidRecord("епізоди", std::to_string(episodes_));
    }
}

// ЛР7: опис сезону - назва, рік і кількість епізодів.
std::string DocSeries::describe() const {
    return title() + " (" + std::to_string(year()) + "), сезон, " +
           std::to_string(episodes_) + " еп.";
}

// ===== ЛР11: потокові оператори сезону =====
#include <iomanip>
#include <iostream>

// Код, назва, рік і епізоди через пробіл, текст через std::quoted, без кінця рядка.
std::ostream& operator<<(std::ostream& os, const DocSeries& s) {
    return os << std::quoted(s.id()) << ' ' << std::quoted(s.title()) << ' ' << s.year() << ' '
              << s.episodes();
}

namespace {
constexpr int kMinYear = 1888; // межі року, як у LibraryItem
constexpr int kMaxYear = 2026;
} // namespace

// Читаємо в локальні змінні, сезон змінюємо лише після всіх перевірок.
std::istream& operator>>(std::istream& is, DocSeries& s) {
    std::string id, title;
    int year = 0, episodes = 0;
    if (is >> std::quoted(id) >> std::quoted(title) >> year >> episodes && !id.empty() &&
        LibraryItem::isValidName(title) && year >= kMinYear && year <= kMaxYear && episodes >= 1) {
        s = DocSeries{id, title, year, episodes}; // точка коміту
        return is;
    }
    is.setstate(std::ios::failbit); // відмова, сезон не змінено
    return is;
}

// ===== ЛР12: двійкове збереження =====
#include "BinaryIO.h"

// Тег і поля в порядку docs/format.md
void DocSeries::serialize(std::ostream& os) const {
    writeU16(os, typeTag());
    writeString(os, id());
    writeString(os, title());
    writeU16(os, static_cast<std::uint16_t>(year()));
    writeU32(os, static_cast<std::uint32_t>(episodes_));
}

// Тег уже прочитала фабрика; перевіряє конструктор, сезон змінюється в кінці.
void DocSeries::deserialize(std::istream& is) {
    const std::string id = readString(is);
    const std::string title = readString(is);
    const int year = readU16(is);
    const int episodes = static_cast<int>(readU32(is));
    *this = DocSeries{id, title, year, episodes}; // точка коміту
}
