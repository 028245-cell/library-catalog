// Book.cpp - реалізація методів класу Book
#include "Book.h"

#include <utility>

// поля задаємо у списку ініціалізації
Book::Book(std::string title, std::string author, int year, int pages)
    : title_(std::move(title)), author_(std::move(author)),
      year_(year), pages_(pages) {
}

std::string Book::title() const { return title_; }

std::string Book::author() const { return author_; }

int Book::year() const { return year_; }

int Book::pages() const { return pages_; }

// вік книги = поточний рік мінус рік видання
int Book::age(int currentYear) const {
    return currentYear - year_;
}
