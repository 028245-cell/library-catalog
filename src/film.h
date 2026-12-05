#pragma once

#include <string>

#include "LibraryItem.h"
#include "actor_list.h"

// Художній фільм - різновид одиниці медіатеки (ЛР6: похідний від LibraryItem).
//
// Інваріант Film:
// 1. title() - коректна назва (тримає база LibraryItem);
// 2. director_ порожній або є коректним ім'ям за тим самим правилом;
// 3. year() лежить у діапазоні [1888, 2026] (тримає база LibraryItem);
// 4. durationMin_ лежить у діапазоні [1, 600];
// 5. totalLicenses_ >= 0;
// 6. 0 <= availableLicenses_ <= totalLicenses_ (зв'язок між полями).
//
// Конструктори (ЛР3, у ЛР6 додано id з типовим значенням):
// - Film()                - "порожній", але коректний фільм "Без назви";
// - explicit Film(title)  - відома лише назва, решта за замовчуванням;
// - Film(title, director, year, durationMin, id) - повний, база - у списку ініціалізації;
// - Film(const Film&)     - копія, теж пише рядок у журнал.
// Некоректні аргументи - виняток InvalidRecord, об'єкт не створюється.
class Film final : public LibraryItem {
public:
    // --- Конструктори й деструктор (ЛР3) ---
    Film();
    explicit Film(std::string title);
    Film(std::string title, std::string director, int year, int durationMin,
         std::string id = "F-000");
    Film(const Film& other);
    Film& operator=(const Film&) = default; // ЛР5
    ~Film();

    // Скільки об'єктів Film зараз існує (для журналу й тестів).
    static int liveCount();

    // --- Читання стану (id(), title(), year() успадковано від LibraryItem)
    const std::string& director() const noexcept { return director_; }
    int durationMin() const noexcept { return durationMin_; }
    const std::string& medium() const noexcept { return medium_; } // ЛР12: носій
    int totalLicenses() const noexcept { return totalLicenses_; }
    int availableLicenses() const noexcept { return availableLicenses_; }

    // --- Обчислювальні методи (нічого не зберігають) ---
    int licensesInUse() const;        // скільки ліцензій зараз видано
    bool isAvailable() const;         // чи є хоч одна вільна ліцензія
    std::string durationText() const; // тривалість у вигляді "1:58"
    using LibraryItem::describe;      // повертає describe(int) з бази
    std::string describe() const override; // ЛР7: опис фільму
    // ЛР7: решта інтерфейсу LibraryItem
    int viewingMinutes() const override { return durationMin(); } // тривалість фільму
    double dailyRent() const override { return 25.0; }           // фіксована ціна за добу
    Film* clone() const override { return new Film(*this); }     // коваріантний тип
    // ЛР12: двійкове збереження, порядок полів - docs/format.md
    void serialize(std::ostream& os) const override;
    void deserialize(std::istream& is) override;
    std::uint16_t typeTag() const override { return kFilmTag; }

    // --- Зміна стану (setTitle() успадковано від LibraryItem): кидають
    //     InvalidRecord і нічого не змінюють, якщо аргумент некоректний ---
    void setDirector(const std::string& director);
    void setDuration(int minutes);
    void setMedium(const std::string& medium); // ЛР12
    void addLicenses(int n); // докупити n > 0 ліцензій
    bool issueLicense();     // false, якщо вільних немає (звичайний стан)
    bool returnLicense();    // false, якщо виданих немає

    // ЛР4: актори фільму
    void addActor(const std::string& name) { actors_.add(name); }
    const ActorList& actors() const noexcept { return actors_; }

private:
    // Перевіряє всі пункти інваріанта в тому самому порядку.
    bool checkInvariant() const;

    // Доступ до checkInvariant() лише для тестів.
    friend class FilmInspector;

    // title_ і year_ перенесено в LibraryItem
    std::string director_;
    int durationMin_ = 1;
    int totalLicenses_ = 0;
    int availableLicenses_ = 0;
    ActorList actors_; // ЛР4: власник масиву імен акторів
    std::string medium_ = "DVD"; // ЛР12: носій (DVD, Blu-ray, цифровий)
};

// ===== ЛР5: порівняння фільмів =====
#include <tuple>

// == і < порівнюють той самий набір полів: режисер, назва, рік.
inline bool operator<(const Film& a, const Film& b) {
    const int ya = a.year(), yb = b.year(); // std::tie потребує змінних
    return std::tie(a.director(), a.title(), ya) < std::tie(b.director(), b.title(), yb);
}
inline bool operator==(const Film& a, const Film& b) {
    const int ya = a.year(), yb = b.year();
    return std::tie(a.director(), a.title(), ya) == std::tie(b.director(), b.title(), yb);
}
inline bool operator!=(const Film& a, const Film& b) { return !(a == b); }

// ===== ЛР5: потокові оператори фільму =====
#include <iosfwd>
std::ostream& operator<<(std::ostream& os, const Film& f);
std::istream& operator>>(std::istream& is, Film& f);

// ЛР11: розбір запису "код;назва;режисер;рік;хвилини". Не кидає: у разі
// відмови повертає false, фільм не змінює, причину записує в reason.
bool parseRecord(const std::string& line, Film& out, std::string& reason);
