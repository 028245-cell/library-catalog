#include "library.h"
#include <iostream>

void Library::save(std::ostream& os) const {
    for (const Film& f : films_) os << f << '\n';
}

void Library::load(std::istream& is) {
    films_.clear();
    Film f;
    while (is >> f) films_.push_back(f);
}
