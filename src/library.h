#pragma once
#include <iosfwd>
#include <vector>

#include "film.h"

// Каталог фільмотеки: збереження й відновлення через << і >>.
class Library {
public:
    void add(const Film& f) { films_.push_back(f); }
    const std::vector<Film>& films() const { return films_; }

    void save(std::ostream& os) const;
    void load(std::istream& is);

private:
    std::vector<Film> films_;
};
