#include "library.h"
#include <algorithm>
#include <iterator>
#include "film.h"

// Повертає вказівники (без володіння) на елементи заданого року.
std::vector<const LibraryItem*> Library::byYear(int year) const {
    return select([year](const LibraryItem& item) { return item.year() == year; });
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

// ===== ЛР9 крок 4: сортування й вибірка =====

namespace {
// Режисер є лише у фільму, для інших носіїв - порожній рядок.
std::string directorOf(const LibraryItem& item) {
    const auto* film = dynamic_cast<const Film*>(&item);
    return film ? film->director() : std::string{};
}
} // namespace

bool yearLess(const LibraryItem& a, const LibraryItem& b) { return a.year() < b.year(); }
bool titleLess(const LibraryItem& a, const LibraryItem& b) { return a.title() < b.title(); }
bool directorLess(const LibraryItem& a, const LibraryItem& b) { return directorOf(a) < directorOf(b); }

std::vector<const LibraryItem*> Library::pointers() const {
    std::vector<const LibraryItem*> result;
    result.reserve(items_.size());
    std::transform(items_.begin(), items_.end(), std::back_inserter(result),
                   [](const auto& item) { return item.get(); });
    return result;
}

// std::sort: рівні елементи можуть переставитися, для одного критерію це неважливо.
std::vector<const LibraryItem*> Library::sorted(const Less& less) const {
    auto result = pointers();
    std::sort(result.begin(), result.end(),
              [&less](const LibraryItem* a, const LibraryItem* b) { return less(*a, *b); });
    return result;
}

// Спершу за роком, потім стабільно за режисером - у межах режисера роки лишаються по порядку.
std::vector<const LibraryItem*> Library::sortedByDirectorThenYear() const {
    auto result = sorted(yearLess);
    std::stable_sort(result.begin(), result.end(),
                     [](const LibraryItem* a, const LibraryItem* b) { return directorLess(*a, *b); });
    return result;
}

std::vector<const LibraryItem*> Library::select(const Pred& pred) const {
    const auto all = pointers();
    std::vector<const LibraryItem*> result;
    std::copy_if(all.begin(), all.end(), std::back_inserter(result),
                 [&pred](const LibraryItem* item) { return pred(*item); });
    return result;
}

std::size_t Library::countIf(const Pred& pred) const {
    return std::count_if(items_.begin(), items_.end(), [&pred](const auto& item) { return pred(*item); });
}

// ===== ЛР9 крок 5: індекс і групування =====

// emplace не перезаписує наявний id: індекс, як і find_if, указує на перший такий елемент.
void Library::add(std::unique_ptr<LibraryItem> item) {
    index_.emplace(item->id(), items_.size());
    items_.push_back(std::move(item));
}

Library::const_iterator Library::findByIdIndexed(const std::string& id) const {
    const auto it = index_.find(id);
    if (it == index_.end()) return items_.end();
    return items_.begin() + it->second;
}

// Ключі мапи впорядковані, тому режисери йдуть за алфавітом без сортування.
std::map<std::string, std::vector<const Film*>> Library::groupByDirector() const {
    std::map<std::string, std::vector<const Film*>> groups;
    for (const auto& item : items_) {
        // режисер є лише у фільмів, інші носії в групування не потрапляють
        if (const auto* film = dynamic_cast<const Film*>(item.get())) groups[film->director()].push_back(film);
    }
    return groups;
}
