#include "actor_list.h"

#include <iostream>

void printActors(ActorList copy) { // навмисно за значенням
    std::cout << copy.size() << '\n';
}

int main() {
    ActorList actors(4);
    actors.add("Іван Миколайчук");
    printActors(actors); // тепер глибока копія

    ActorList copy = actors;
    actors.at(0) = "Інший актор"; // змінюємо лише оригінал
    std::cout << "оригінал: " << actors.at(0) << '\n';
    std::cout << "копія: " << copy.at(0) << '\n';
    return 0;
}
