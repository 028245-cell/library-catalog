#pragma once

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

// Та сама роль, що й ActorList, але за правилом нуля:
// пам'яттю керує std::vector, п'ять функцій генерує компілятор.
class ActorListV2 {
public:
    void add(std::string name) { items_.push_back(std::move(name)); }
    std::string& at(std::size_t i) { return items_.at(i); }
    const std::string& at(std::size_t i) const { return items_.at(i); }
    std::size_t size() const { return items_.size(); }

private:
    std::vector<std::string> items_; // власник усередині
};
