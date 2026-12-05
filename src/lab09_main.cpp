#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "doc_series.h"
#include "film.h"
#include "library.h"

// Тестовий набір із восьми фільмів
std::vector<std::unique_ptr<LibraryItem>> sampleFilms() {
    std::vector<std::unique_ptr<LibraryItem>> films;
    films.push_back(std::make_unique<Film>("Земля", "Олександр Довженко", 1930, 75, "F-001"));
    films.push_back(std::make_unique<Film>("Тіні забутих предків", "Сергій Параджанов", 1965, 97, "F-002"));
    films.push_back(std::make_unique<Film>("Атлантида", "Валентин Васянович", 2019, 106, "F-003"));
    films.push_back(std::make_unique<Film>("Арсенал", "Олександр Довженко", 1929, 70, "F-004"));
    films.push_back(std::make_unique<Film>("Кіборги", "Ахтем Сеітаблаєв", 2017, 113, "F-005"));
    films.push_back(std::make_unique<Film>("Відблиск", "Валентин Васянович", 2021, 125, "F-006"));
    films.push_back(std::make_unique<Film>("Мої думки тихі", "Антоніо Лукіч", 2019, 104, "F-007"));
    films.push_back(std::make_unique<Film>("Памфір", "Дмитро Сухолиткий-Собчук", 2022, 102, "F-008"));
    return films;
}

int main() {
    // Крок 2: завантаження з reserve і range-for по самій Library
    Library lib;
    lib.load(sampleFilms());
    std::cout << "Завантажено " << lib.size() << ":";
    for (const auto& item : lib) std::cout << ' ' << item->id();
    std::cout << '\n';

    // Крок 3: пошук через find_if (є і немає), any_of, all_of, max_element
    auto it = lib.findById("F-003");
    std::cout << "F-003: " << (it != lib.end() ? (*it)->title() : "немає") << '\n';
    it = lib.findById("F-999");
    std::cout << "F-999: " << (it != lib.end() ? (*it)->title() : "немає") << '\n';
    std::cout << "Є фільм до 1930 року: "
              << (lib.anyOf([](const LibraryItem& i) { return i.year() < 1930; }) ? "так" : "ні") << '\n';
    std::cout << "Усі довші за 90 хв: "
              << (lib.allOf([](const LibraryItem& i) { return i.viewingMinutes() > 90; }) ? "так" : "ні")
              << '\n';
    std::cout << "Найдовший: " << lib.longestViewing()->describe() << '\n';

    // Крок 4: каталог у трьох порядках і вибірка через copy_if
    auto printList = [](const std::vector<const LibraryItem*>& items) {
        for (const auto* item : items) std::cout << "  " << item->describe() << '\n';
    };
    std::cout << "\nЗа роком:\n";
    printList(lib.sorted());
    std::cout << "За назвою:\n";
    printList(lib.sorted(titleLess));
    std::cout << "За режисером, у межах режисера за роком:\n";
    printList(lib.sortedByDirectorThenYear());
    auto after2015 = [](const LibraryItem& i) { return i.year() > 2015; };
    std::cout << "Після 2015 року (" << lib.countIf(after2015) << "):\n";
    printList(lib.select(after2015));

    // Крок 5: індекс на std::map і групування за режисером
    std::cout << "\nF-005 через find_if: " << (*lib.findById("F-005"))->title()
              << ", через індекс: " << (*lib.findByIdIndexed("F-005"))->title() << '\n';
    std::cout << "Групування за режисером:\n";
    for (const auto& [director, films] : lib.groupByDirector()) {
        std::cout << "  " << director << ": " << films.size() << '\n';
    }

    // час двох варіантів пошуку на 100000 записів
    Library big;
    for (int i = 0; i < 100000; ++i) {
        big.add(std::make_unique<DocSeries>("D-" + std::to_string(i), "Сезон", 2020, 1));
    }
    using Clock = std::chrono::steady_clock;
    using Micro = std::chrono::microseconds;
    const auto t0 = Clock::now();
    const auto linear = big.findById("D-99999");
    const auto t1 = Clock::now();
    const auto indexed = big.findByIdIndexed("D-99999");
    const auto t2 = Clock::now();
    std::cout << "100000 записів, D-99999: find_if "
              << std::chrono::duration_cast<Micro>(t1 - t0).count() << " мкс, index_.find "
              << std::chrono::duration_cast<Micro>(t2 - t1).count() << " мкс, "
              << (linear == indexed ? "той самий елемент" : "різні елементи") << '\n';

    // Крок 6: згортка accumulate, описи transform, списання remove-erase
    std::cout << "\nСумарна тривалість: " << lib.totalMinutes() << " хв\n";
    std::cout << "Описи:\n";
    for (const auto& text : lib.descriptions()) std::cout << "  " << text << '\n';
    const std::size_t before = lib.size();
    const std::size_t removed = lib.removeOlderThan(1960);
    std::cout << "Списано фільмів до 1960 року: " << removed << ", розмір " << before << " -> "
              << lib.size() << '\n';
    std::cout << "F-001 після списання: "
              << (lib.findByIdIndexed("F-001") != lib.end() ? "є" : "немає") << '\n';
}
