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
