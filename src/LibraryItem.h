#pragma once

#include <string>

// Одиниця медіатеки (фільмотеки) - базовий клас ієрархії ЛР6.
// Тут лише спільні для всіх одиниць фонду поля: id, назва, рік.
// Інваріант: title_ - коректна назва, year_ у діапазоні [1888, 2026].
class LibraryItem {
public:
    // Віртуальний деструктор: елементи видаляються через unique_ptr на базу.
    virtual ~LibraryItem() = default;

    // Константні геттери спільних полів.
    const std::string& id() const { return id_; }
    const std::string& title() const { return title_; }
    int year() const { return year_; }

    // Зміна назви з перевіркою: false і без змін, якщо назва погана.
    bool setTitle(const std::string& title);

    // Перевірка формату назви чи імені; об'єкт не потрібен.
    static bool isValidName(const std::string& name);

    // ЛР6 крок 5: два перевантаження describe
    std::string describe() const;          // назва й рік
    std::string describe(int width) const; // те саме з лінією ширини width

protected:
    // Захищений конструктор: створюють лише похідні класи.
    LibraryItem(std::string id, std::string title, int year);

private:
    std::string id_;    // інвентарний ідентифікатор
    std::string title_; // назва
    int year_;          // рік
};

// ЛР6 крок 3: картка одиниці фонду - лише спільні поля бази.
// Працює для будь-якого похідного класу без приведення типів.
void printCard(const LibraryItem& item);
