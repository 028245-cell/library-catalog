#pragma once

#include <cstdint>
#include <iosfwd>
#include <memory>
#include <string>

// Носій фільмотеки - абстрактний базовий клас (ЛР7).
// Спільні поля: id, назва, рік. Інваріант: title_ - коректна назва,
// year_ у діапазоні [1888, 2026].
// Об'єкт LibraryItem створити не можна: є чисто віртуальні методи.
class LibraryItem {
public:
    // Віртуальний деструктор: елементи видаляються через unique_ptr на базу.
    virtual ~LibraryItem() = default;

    // ЛР7: інтерфейс носія - чисто віртуальні константні методи.
    virtual std::string describe() const = 0; // текстовий опис
    virtual int viewingMinutes() const = 0;   // тривалість перегляду, хв
    virtual double dailyRent() const = 0;     // вартість оренди на добу, грн
    virtual LibraryItem* clone() const = 0;   // копія того самого типу

    // ЛР12: двійкове збереження, порядок полів - docs/format.md
    virtual void serialize(std::ostream& os) const = 0; // тег і поля
    virtual void deserialize(std::istream& is) = 0;     // поля без тегу
    virtual std::uint16_t typeTag() const = 0;          // тег типу у файлі

    // Константні геттери спільних полів.
    const std::string& id() const noexcept { return id_; }
    const std::string& title() const noexcept { return title_; }
    int year() const noexcept { return year_; }

    // Зміна назви з перевіркою: InvalidRecord і без змін, якщо назва погана.
    void setTitle(const std::string& title);

    // Перевірка формату назви чи імені; об'єкт не потрібен.
    static bool isValidName(const std::string& name);

    // ЛР6: опис з лінією ширини width (викликає віртуальний describe()).
    std::string describe(int width) const;

protected:
    // Захищений конструктор: створюють лише похідні класи.
    LibraryItem(std::string id, std::string title, int year);

private:
    std::string id_;    // інвентарний ідентифікатор
    std::string title_; // назва
    int year_;          // рік
};

// ЛР6 крок 3: картка одиниці фонду - лише спільні поля бази.
void printCard(const LibraryItem& item);

// ЛР12: теги типів у файлі каталогу
constexpr std::uint16_t kFilmTag = 1;
constexpr std::uint16_t kDocSeriesTag = 2;

// Фабрика: заготовка потрібного класу, поля потім читає deserialize.
// Невідомий тег - StorageError.
std::unique_ptr<LibraryItem> makeItem(std::uint16_t tag);
