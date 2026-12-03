#include "money.h"
#include <iomanip>
#include <iostream>

// Формат 123.45; перехід на новий рядок не виводимо.
std::ostream& operator<<(std::ostream& os, const Money& m) {
    const auto saved = os.flags();
    const char fill = os.fill();
    long long v = m.total();
    if (v < 0) { os << '-'; v = -v; }
    os << v / 100 << '.' << std::setw(2) << std::setfill('0') << v % 100;
    os.flags(saved); // повертаємо стан потоку
    os.fill(fill);
    return os;
}

// Читаємо в локальні змінні, суму змінюємо лише після успіху.
std::istream& operator>>(std::istream& is, Money& m) {
    long long h = 0;
    char dot = 0;
    int c = 0;
    if (is >> h >> dot >> c && dot == '.' && c >= 0 && c < 100)
        m = Money(h, c);
    else
        is.setstate(std::ios::failbit); // об'єкт не змінено
    return is;
}
