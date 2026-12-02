// Book.h - оголошення класу Book (книга в каталозі бібліотеки)
#pragma once

#include <string>

class Book {
public:
    // конструктор приймає всі поля
    Book(std::string title, std::string author, int year, int pages);

    // методи доступу (тільки читання)
    std::string title() const;
    std::string author() const;
    int year() const;
    int pages() const;

    // скільки років книзі на вказаний рік
    int age(int currentYear) const;

private:
    std::string title_;   // назва
    std::string author_;  // автор
    int year_ = 0;        // рік видання
    int pages_ = 0;       // кількість сторінок
};
