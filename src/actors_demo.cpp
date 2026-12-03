#include "actor_list.h"

#include <iostream>

int main() {
    ActorList actors(4);
    actors.add("Іван Миколайчук");
    actors.add("Лариса Кадочникова");
    for (std::size_t i = 0; i < actors.size(); ++i) {
        std::cout << actors.at(i) << '\n';
    }
    return 0;
}
