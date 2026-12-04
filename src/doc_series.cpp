#include "doc_series.h"

#include <stdexcept>
#include <utility>

// Спершу база LibraryItem (id, назва, рік), потім власне поле episodes_.
DocSeries::DocSeries(std::string id, std::string title, int year, int episodes)
    : LibraryItem{std::move(id), std::move(title), year}, episodes_{episodes} {
    if (episodes_ < 1) {
        throw std::out_of_range("DocSeries: episodes must be >= 1");
    }
}
