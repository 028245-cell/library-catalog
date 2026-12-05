#include "library.h"
#include <algorithm>

// Повертає вказівники (без володіння) на елементи заданого року.
std::vector<const LibraryItem*> Library::byYear(int year) const {
    std::vector<const LibraryItem*> result;
    for (const auto& item : items_) {
        if (item->year() == year) result.push_back(item.get());
    }
    return result;
}

// ===== ЛР7 крок 4: поліморфне виведення каталогу =====
#include <iostream>

// Кожен елемент сам друкує свій опис - динамічні виклики через вказівник.
void Library::printCatalog() const {
    for (const auto& item : items_) {
        std::cout << item->describe() << " | " << item->viewingMinutes() << " хв | "
                  << item->dailyRent() << " грн/добу\n";
    }
}

// ===== ЛР7 крок 5: поліморфні операції над колекцією =====

// Сума вартості оренди всіх елементів за добу.
double Library::totalDailyRent() const {
    double sum = 0.0;
    for (const auto& item : items_) {
        sum += item->dailyRent(); // динамічний виклик
    }
    return sum;
}

// Елемент із найбільшою тривалістю перегляду.
const LibraryItem* Library::longestViewing() const {
    const auto it = std::max_element(items_.begin(), items_.end(), [](const auto& a, const auto& b) {
        return a->viewingMinutes() < b->viewingMinutes();
    });
    return it == items_.end() ? nullptr : it->get();
}

// Описи елементів, для яких предикат повертає true.
std::vector<std::string> Library::filter(
    const std::function<bool(const LibraryItem&)>& pred) const {
    std::vector<std::string> result;
    for (const auto& item : items_) {
        if (pred(*item)) result.push_back(item->describe());
    }
    return result;
}

// ===== ЛР9 крок 2: завантаження каталогу =====

// Місце під усі елементи виділяється одразу, без перевиділень під час додавання.
void Library::load(std::vector<std::unique_ptr<LibraryItem>> items) {
    items_.reserve(items_.size() + items.size());
    for (auto& item : items) add(std::move(item));
}

// ===== ЛР9 крок 3: пошук і перевірки =====

Library::const_iterator Library::findById(const std::string& id) const {
    return std::find_if(items_.begin(), items_.end(),
                        [&id](const auto& item) { return item->id() == id; });
}

bool Library::anyOf(const Pred& pred) const {
    return std::any_of(items_.begin(), items_.end(), [&pred](const auto& item) { return pred(*item); });
}

bool Library::allOf(const Pred& pred) const {
    return std::all_of(items_.begin(), items_.end(), [&pred](const auto& item) { return pred(*item); });
}
