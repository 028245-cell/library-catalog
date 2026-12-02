// main.cpp - створюємо кілька книг і виводимо їх
#include <iostream>
#include <vector>

#include "Book.h"

int main() {
    std::cout << "Variant 1: Library catalog\n\n";

    // колекція з чотирьох книг
    std::vector<Book> items = {
        Book("Kobzar", "Taras Shevchenko", 1840, 114),
        Book("Zakhar Berkut", "Ivan Franko", 1883, 220),
        Book("Lisova pisnia", "Lesia Ukrainka", 1911, 120),
        Book("Intermezzo", "Mykhailo Kotsiubynskyi", 1908, 32)
    };

    // виводимо стан кожної книги через публічні методи
    for (const auto& item : items) {
        std::cout << item.title() << " | " << item.author()
                  << " | " << item.year() << " | " << item.pages()
                  << " pages | age: " << item.age(2026) << " years\n";
    }

    return 0;
}
