#pragma once

#include <cstddef>
#include <vector>

// ЛР8: шаблон контейнера каталогу. Про фільми він нічого не знає:
// тип елемента T - параметр шаблону.
template <typename T>
class Catalog {
public:
    void add(const T& item) { items_.push_back(item); }
    std::size_t size() const { return items_.size(); }
    bool empty() const { return items_.empty(); }
    // за межами - виняток std::out_of_range (його кидає vector::at)
    const T& at(std::size_t i) const { return items_.at(i); }

private:
    std::vector<T> items_; // поки що сховище - стандартний вектор
};
