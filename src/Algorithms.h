#pragma once

#include <cstddef>
#include <iostream>
#include <type_traits>

#include "Catalog.h"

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

// Виведення всіх елементів у потік (за замовчуванням std::cout).
template <typename Container>
void printAll(const Container& c, std::ostream& os = std::cout) {
    // typename обов'язкове: ім'я залежить від параметра шаблону
    using Iter = typename Container::const_iterator;
    if constexpr (std::is_arithmetic_v<typename Container::value_type>) {
        // числа - в один рядок через кому
        for (Iter it = c.begin(); it != c.end(); ++it) {
            if (it != c.begin()) os << ", ";
            os << *it;
        }
        os << '\n';
    } else {
        // решта - по одному на рядок
        for (Iter it = c.begin(); it != c.end(); ++it) {
            os << *it << '\n';
        }
    }
}

// Новий Catalog із результатів застосування f до кожного елемента.
template <typename Container, typename Func>
auto transformTo(const Container& c, Func f) {
    using R = std::decay_t<decltype(f(*c.begin()))>; // тип результату f
    Catalog<R> result;
    for (const auto& item : c) result.add(f(item));
    return result;
}

// Зведення до одного значення: acc = op(acc, елемент), починаючи з init.
template <typename Container, typename T, typename Op>
T reduce(const Container& c, T init, Op op) {
    for (const auto& item : c) init = op(init, item);
    return init;
}

// ЛР8 крок 7: повна спеціалізація printAll для Catalog<bool>.
// Загальна версія надрукувала б 1 і 0, бо bool - арифметичний тип.
template <>
inline void printAll<Catalog<bool>>(const Catalog<bool>& c, std::ostream& os) {
    for (auto it = c.begin(); it != c.end(); ++it) {
        if (it != c.begin()) os << ", ";
        os << (*it ? "так" : "ні");
    }
    os << '\n';
}
