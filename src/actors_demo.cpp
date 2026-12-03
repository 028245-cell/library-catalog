#include "actor_list.h"

#include <iostream>

void printActors(ActorList copy) { // навмисно за значенням
    std::cout << copy.size() << '\n';
}

int main() {
    ActorList actors(4);
    actors.add("Іван Миколайчук");
    printActors(actors); // тут спрацює згенерована копія
    return 0;
}
