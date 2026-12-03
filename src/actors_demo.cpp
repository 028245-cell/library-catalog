#include "actor_list.h"

#include <iostream>

int main() {
    ActorList a(4);
    a.add("Іван Миколайчук");
    a.add("Лариса Кадочникова");

    ActorList b(4);
    b.add("Тетяна Бестаєва");
    b = a; // присвоєння звичайному об'єкту
    std::cout << "b: " << b.size() << '\n';

    ActorList empty;
    empty = a; // присвоєння порожньому об'єкту
    std::cout << "empty: " << empty.size() << '\n';

    std::cout << "до a = a: " << a.size() << '\n';
    a = a; // самоприсвоєння
    std::cout << "після a = a: " << a.size() << '\n';
    return 0;
}
