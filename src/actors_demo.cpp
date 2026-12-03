#include "actor_list.h"

#include <iostream>
#include <vector>

int main() {
    std::vector<ActorList> v; // без reserve
    for (int i = 0; i < 8; ++i) {
        v.push_back(ActorList(2));
    }
    std::cout << "копіювань: " << ActorList::copies << '\n';
    std::cout << "переміщень: " << ActorList::moves << '\n';
    return 0;
}
