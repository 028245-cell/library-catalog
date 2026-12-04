// ЛР6 крок 7: ромб. Файл не входить до основної збірки.
#include <iostream>
#include <string>
#include <utility>

// Спільна база: одиниця медіатеки
class Item {
public:
    explicit Item(std::string id) : id_{std::move(id)} { std::cout << "Item ctor " << id_ << '\n'; }
    const std::string& id() const { return id_; }

private:
    std::string id_;
};

// Художній фільм
class Feature : public virtual Item {
public:
    Feature() : Item{"FE-000"} { std::cout << "Feature ctor\n"; }
};

// Документальний фільм
class Documentary : public virtual Item {
public:
    Documentary() : Item{"DO-000"} { std::cout << "Documentary ctor\n"; }
};

// Документально-художній фільм: і художній, і документальний
class Docudrama : public Feature, public Documentary {
public:
    Docudrama() : Item{"DD-000"}, Feature{}, Documentary{} { std::cout << "Docudrama ctor\n"; }
};

int main() {
    Docudrama d;
    std::cout << "sizeof(Docudrama) = " << sizeof(Docudrama) << '\n';
#ifndef SIZE_ONLY
    std::cout << "id = " << d.id() << '\n'; // звертання до члена спільної бази
    Item* p = &d;                          // перетворення до спільної бази
    std::cout << "через Item*: " << p->id() << '\n';
#endif
}
