#include "money.h"
#include <iostream>

int main() {
    Money a(25, 50), b(10, 0);
    std::cout << "a = " << a.hryvnias() << " грн " << a.cents() << " коп\n";
    std::cout << "b = " << b.hryvnias() << " грн " << b.cents() << " коп\n";
    // Крок 2: результати в копійках
    std::cout << "a + b = " << (a + b).total() << " коп\n";
    std::cout << "a - b = " << (a - b).total() << " коп\n";
    std::cout << "a * 3 = " << (a * 3).total() << " коп\n";
    std::cout << "3 * a = " << (3 * a).total() << " коп\n";
    std::cout << "-a = " << (-a).total() << " коп\n";
}
