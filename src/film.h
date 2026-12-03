#pragma once

#include <string>

#include "actor_list.h"

// Фільм у каталозі фільмотеки з ліцензіями на перегляд.
//
// Інваріант Film:
// 1. title_ - коректна назва: не порожня, не з одних пробілів,
//    не довша за 100 символів;
// 2. director_ порожній або є коректним ім'ям за тим самим правилом;
// 3. year_ лежить у діапазоні [1888, 2026] і після створення не змінюється;
// 4. durationMin_ лежить у діапазоні [1, 600];
// 5. totalLicenses_ >= 0;
// 6. 0 <= availableLicenses_ <= totalLicenses_ (зв'язок між полями).
//
// Конструктори (ЛР3):
// - Film()                - "порожній", але коректний фільм "Без назви";
// - explicit Film(title)  - відома лише назва, решта за замовчуванням;
// - Film(title, director, year, durationMin) - повний, усі перевірки тут;
// - Film(const Film&)     - копія, теж пише рядок у журнал.
// Некоректні аргументи - виняток, об'єкт не створюється.
class Film {
public:
    // --- Конструктори й деструктор (ЛР3) ---
    Film();
    explicit Film(std::string title);
    Film(std::string title, std::string director, int year, int durationMin);
    Film(const Film& other);
    Film& operator=(const Film&) = default; // ЛР5
    ~Film();

    // Скільки об'єктів Film зараз існує (для журналу й тестів).
    static int liveCount();

    // --- Читання стану (рядки - за const-посиланням, числа - за значенням)
    const std::string& title() const { return title_; }
    const std::string& director() const { return director_; }
    int year() const { return year_; }
    int durationMin() const { return durationMin_; }
    int totalLicenses() const { return totalLicenses_; }
    int availableLicenses() const { return availableLicenses_; }

    // --- Обчислювальні методи (нічого не зберігають) ---
    int licensesInUse() const;        // скільки ліцензій зараз видано
    bool isAvailable() const;         // чи є хоч одна вільна ліцензія
    std::string durationText() const; // тривалість у вигляді "1:58"

    // --- Зміна стану: повертають false і нічого не змінюють,
    //     якщо аргумент некоректний або операція неможлива ---
    bool setTitle(const std::string& title);
    bool setDirector(const std::string& director);
    bool setDuration(int minutes);
    bool addLicenses(int n); // докупити n > 0 ліцензій
    bool issueLicense();     // видати одну ліцензію на перегляд
    bool returnLicense();    // повернути одну видану ліцензію

    // ЛР4: актори фільму
    void addActor(const std::string& name) { actors_.add(name); }
    const ActorList& actors() const { return actors_; }

    // Перевірка формату назви чи імені; об'єкт не потрібен.
    static bool isValidName(const std::string& name);

private:
    // Перевіряє всі пункти інваріанта в тому самому порядку.
    bool checkInvariant() const;

    // Доступ до checkInvariant() лише для тестів.
    friend class FilmInspector;

    std::string title_;
    std::string director_;
    int year_; // ЛР5: без const, бо sort і >> потребують присвоєння
    int durationMin_ = 1;
    int totalLicenses_ = 0;
    int availableLicenses_ = 0;
    ActorList actors_; // ЛР4: власник масиву імен акторів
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
