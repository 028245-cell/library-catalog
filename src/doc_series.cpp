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
