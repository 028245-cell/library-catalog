#pragma once

#include <string>

#include "LibraryItem.h"

// Документальний серіал - різновид одиниці медіатеки з кількістю епізодів.
class DocSeries final : public LibraryItem {
public:
    // База ініціалізується у списку ініціалізації, далі власне поле.
    DocSeries(std::string id, std::string title, int year, int episodes);

    int episodes() const { return episodes_; }
    void addEpisode() { ++episodes_; } // вийшов новий епізод

private:
    int episodes_; // кількість епізодів, >= 1
};
