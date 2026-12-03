#include "money.h"
#include <iostream>

int main() {
    Money a(25, 50), b(10, 0);
    std::cout << "a = " << a.hryvnias() << " грн " << a.cents() << " коп\n";
    std::cout << "b = " << b.hryvnias() << " грн " << b.cents() << " коп\n";
}
