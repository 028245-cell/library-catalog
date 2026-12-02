#pragma once

#include <string>

// Фільм у каталозі фільмотеки з ліцензіями на перегляд.
//
// Інваріант Film:
// 1. title_ - коректна назва: не порожня, не з одних пробілів,
//    не довша за 100 символів;
// 2. director_ порожній або є коректним ім'ям за тим самим правилом;
// 3. year_ лежить у діапазоні [1888, 2026];
// 4. durationMin_ лежить у діапазоні [1, 600];
// 5. totalLicenses_ >= 0;
// 6. 0 <= availableLicenses_ <= totalLicenses_ (зв'язок між полями).
class Film {
public:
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
    bool setYear(int year);
    bool setDuration(int minutes);
    bool addLicenses(int n); // докупити n > 0 ліцензій
    bool issueLicense();     // видати одну ліцензію на перегляд
    bool returnLicense();    // повернути одну видану ліцензію

    // Перевірка формату назви чи імені; об'єкт не потрібен.
    static bool isValidName(const std::string& name);

private:
    // Перевіряє всі пункти інваріанта в тому самому порядку.
    bool checkInvariant() const;

    // Доступ до checkInvariant() лише для тестів.
    friend class FilmInspector;

    std::string title_;
    std::string director_;
    int year_ = 1888;
    int durationMin_ = 1;
    int totalLicenses_ = 0;
    int availableLicenses_ = 0;
};
