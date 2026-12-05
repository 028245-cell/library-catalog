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
