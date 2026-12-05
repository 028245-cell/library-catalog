#include "library.h"
#include <algorithm>
#include <iterator>
#include <numeric>
#include "Errors.h"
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
    return std::accumulate(items_.begin(), items_.end(), 0.0,
                           [](double sum, const auto& item) { return sum + item->dailyRent(); });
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
    const auto found = select(pred);
    std::vector<std::string> result;
    std::transform(found.begin(), found.end(), std::back_inserter(result),
                   [](const LibraryItem* item) { return item->describe(); });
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

// ===== ЛР9 крок 6: згортка, описи, видалення =====

int Library::totalMinutes() const {
    return std::accumulate(items_.begin(), items_.end(), 0,
                           [](int sum, const auto& item) { return sum + item->viewingMinutes(); });
}

std::vector<std::string> Library::descriptions() const {
    std::vector<std::string> result;
    result.reserve(items_.size());
    std::transform(items_.begin(), items_.end(), std::back_inserter(result),
                   [](const auto& item) { return item->describe(); });
    return result;
}

// Ідіома remove-erase: remove_if лише зсуває потрібні елементи на початок, розмір змінює erase.
std::size_t Library::removeOlderThan(int year) {
    const std::size_t before = items_.size();
    const auto newEnd = std::remove_if(items_.begin(), items_.end(),
                                       [year](const auto& item) { return item->year() < year; });
    items_.erase(newEnd, items_.end());
    rebuildIndex();
    return before - items_.size();
}

void Library::rebuildIndex() {
    index_.clear();
    std::size_t pos = 0;
    for (const auto& item : items_) index_.emplace(item->id(), pos++);
}

// ===== ЛР10: винятки =====

// Тут відсутність фільму - помилка, тому кидаємо FilmNotFound.
const LibraryItem& Library::getById(const std::string& id) const {
    const auto it = findByIdIndexed(id);
    if (it == end()) throw FilmNotFound(id);
    return **it;
}

// Сильна гарантія: у разі винятку каталог лишається незмінним.
void Library::importBatch(const std::vector<Film>& batch) {
    std::vector<std::unique_ptr<LibraryItem>> items; // копія колекції
    items.reserve(items_.size() + batch.size());     // може кинути
    for (const auto& item : items_) items.emplace_back(item->clone()); // може кинути
    auto index = index_;                             // може кинути
    for (const Film& film : batch) {
        if (index.count(film.id()) != 0) throw DuplicateId(film.id());
        index.emplace(film.id(), items.size());        // може кинути
        items.push_back(std::make_unique<Film>(film)); // може кинути
    }
    items_.swap(items); // точка коміту: swap не кидає
    index_.swap(index); // не кидає
}

// ===== ЛР12: заміна вмісту після завантаження з файлу =====

// Індекс за кодом не читається з файлу, а будується з нових записів.
void Library::replaceAll(std::vector<std::unique_ptr<LibraryItem>> items) {
    std::map<std::string, std::size_t> index;
    for (std::size_t i = 0; i < items.size(); ++i) index.emplace(items[i]->id(), i); // може кинути
    items_.swap(items); // точка коміту: swap не кидає
    index_.swap(index); // не кидає
}
