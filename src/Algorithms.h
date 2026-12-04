#pragma once

#include <cstddef>

// ЛР8: шаблонні функції над будь-яким контейнером.
// Жодного класу предметної області тут немає.

// Пошук першого елемента, для якого pred повертає true.
// Повертає вказівник на елемент або nullptr, якщо нічого не знайдено.
template <typename Container, typename Pred>
const typename Container::value_type* findIf(const Container& c, Pred pred) {
    for (const auto& item : c) {
        if (pred(item)) return &item;
    }
    return nullptr;
}

// Кількість елементів, для яких pred повертає true.
template <typename Container, typename Pred>
std::size_t countIf(const Container& c, Pred pred) {
    std::size_t count = 0;
    for (const auto& item : c) {
        if (pred(item)) ++count;
    }
    return count;
}
