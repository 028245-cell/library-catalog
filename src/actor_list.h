#pragma once

#include <cstddef>
#include <string>

// Динамічний масив імен акторів фільму (пам'ять через new[]).
class ActorList {
public:
    ActorList() = default;
    explicit ActorList(std::size_t capacity);
    ~ActorList(); // звільняє власний блок
    ActorList(const ActorList& other); // глибока копія
    ActorList& operator=(const ActorList& rhs); // copy-and-swap

    void add(const std::string& name);          // додає актора
    std::string& at(std::size_t i);             // доступ з перевіркою межі
    const std::string& at(std::size_t i) const;
    std::size_t size() const { return size_; }

    friend void swap(ActorList& a, ActorList& b) noexcept;

private:
    std::string* items_ = nullptr; // власний блок пам'яті
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};
