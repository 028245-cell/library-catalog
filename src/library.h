#pragma once
#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "LibraryItem.h"

class Film; // для групування за режисером

// ЛР9 крок 4: критерії сортування (режисер є лише у Film)
bool yearLess(const LibraryItem& a, const LibraryItem& b);
bool titleLess(const LibraryItem& a, const LibraryItem& b);
bool directorLess(const LibraryItem& a, const LibraryItem& b);

// Каталог фільмотеки (ЛР6, ЛР7): різнорідні одиниці фонду в одному контейнері.
// Каталог володіє елементами через std::unique_ptr на базу.
// ЛР10, гарантії щодо винятків для решти публічних методів:
// - сильна: getById, at і решта константних методів (нічого не змінюють);
// - базова: add, load (частина партії може лишитися), removeOlderThan;
// - не кидають: size, clear, begin, end.
class Library {
public:
    void add(std::unique_ptr<LibraryItem> item); // ЛР9: оновлює й індекс
    std::size_t size() const noexcept { return items_.size(); }
    void clear() noexcept { items_.clear(); index_.clear(); } // ЛР7 крок 8: знищує всі елементи
    const LibraryItem& at(std::size_t i) const { return *items_.at(i); }

    // Вибірка за роком через спільний інтерфейс бази.
    std::vector<const LibraryItem*> byYear(int year) const;

    // ЛР7 крок 4: виведення всього каталогу одним циклом, без if за типом.
    void printCatalog() const;

    // ЛР7 крок 5: операції лише через інтерфейс, без імен конкретних класів.
    double totalDailyRent() const;              // сума оренди за добу
    const LibraryItem* longestViewing() const;  // найдовший перегляд, nullptr якщо порожньо
    std::vector<std::string> filter(const std::function<bool(const LibraryItem&)>& pred) const;

    // ЛР9 крок 2: ітератори базового вектора - Library працює в range-for і алгоритмах
    using const_iterator = std::vector<std::unique_ptr<LibraryItem>>::const_iterator;
    const_iterator begin() const noexcept { return items_.begin(); }
    const_iterator end() const noexcept { return items_.end(); }
    void load(std::vector<std::unique_ptr<LibraryItem>> items); // завантаження з reserve
    void replaceAll(std::vector<std::unique_ptr<LibraryItem>> items); // ЛР12: сильна гарантія

    // ЛР9 крок 3: пошук і перевірки через алгоритми
    using Pred = std::function<bool(const LibraryItem&)>;
    const_iterator findById(const std::string& id) const; // end(), якщо не знайдено
    const LibraryItem& getById(const std::string& id) const; // ЛР10: FilmNotFound, якщо не знайдено
    bool anyOf(const Pred& pred) const;
    bool allOf(const Pred& pred) const;

    // ЛР9 крок 4: сортування й вибірка - вектори вказівників без володіння
    using Less = std::function<bool(const LibraryItem&, const LibraryItem&)>;
    std::vector<const LibraryItem*> sorted(const Less& less = yearLess) const;
    std::vector<const LibraryItem*> sortedByDirectorThenYear() const;
    std::vector<const LibraryItem*> select(const Pred& pred) const;
    std::size_t countIf(const Pred& pred) const;

    // ЛР9 крок 5: індекс за id на std::map і групування за режисером
    const_iterator findByIdIndexed(const std::string& id) const; // end(), якщо не знайдено
    std::map<std::string, std::vector<const Film*>> groupByDirector() const;

    // ЛР9 крок 6: згортка, описи й видалення за умовою
    int totalMinutes() const; // сумарна тривалість колекції, хв
    std::vector<std::string> descriptions() const;
    std::size_t removeOlderThan(int year); // списує записи, старші за year; повертає кількість

    // ЛР10: сильна гарантія - у разі винятку каталог лишається незмінним
    void importBatch(const std::vector<Film>& batch);

private:
    std::vector<const LibraryItem*> pointers() const; // вказівники на всі елементи
    void rebuildIndex(); // після видалення позиції зсуваються
    std::vector<std::unique_ptr<LibraryItem>> items_;
    std::map<std::string, std::size_t> index_; // id -> позиція в items_
};
