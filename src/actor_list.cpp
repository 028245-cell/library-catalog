#include "actor_list.h"

#include <stdexcept>
#include <utility>

ActorList::ActorList(std::size_t capacity)
    : items_(new std::string[capacity]), capacity_(capacity) {}

void ActorList::add(const std::string& name) {
    if (size_ == capacity_) { // місця немає: блок удвічі більший
        const std::size_t newCap = capacity_ == 0 ? 2 : capacity_ * 2;
        std::string* bigger = new std::string[newCap];
        for (std::size_t i = 0; i < size_; ++i) {
            bigger[i] = std::move(items_[i]);
        }
        delete[] items_;
        items_ = bigger;
        capacity_ = newCap;
    }
    items_[size_++] = name;
}

std::string& ActorList::at(std::size_t i) {
    if (i >= size_) {
        throw std::out_of_range("ActorList: index out of range");
    }
    return items_[i];
}

const std::string& ActorList::at(std::size_t i) const {
    if (i >= size_) {
        throw std::out_of_range("ActorList: index out of range");
    }
    return items_[i];
}

ActorList::~ActorList() {
    delete[] items_;
}

ActorList::ActorList(const ActorList& other)
    : items_(new std::string[other.capacity_]),
      size_(other.size_), capacity_(other.capacity_) {
    for (std::size_t i = 0; i < size_; ++i) {
        items_[i] = other.items_[i]; // поелементна копія
    }
    ++copies;
}

void swap(ActorList& a, ActorList& b) noexcept {
    std::swap(a.items_, b.items_);
    std::swap(a.size_, b.size_);
    std::swap(a.capacity_, b.capacity_);
}

ActorList& ActorList::operator=(const ActorList& rhs) {
    ActorList copy(rhs); // якщо new кине виняток, *this не зміниться
    swap(*this, copy);
    return *this;        // старий блок звільнить деструктор copy
}

ActorList::ActorList(ActorList&& other) noexcept
    : items_(other.items_), size_(other.size_),
      capacity_(other.capacity_) {
    other.items_ = nullptr; // джерело лишається живим,
    other.size_ = 0;        // але вже без ресурсу
    other.capacity_ = 0;
    ++moves;
}

ActorList& ActorList::operator=(ActorList&& rhs) noexcept {
    ActorList tmp(std::move(rhs)); // rhs лишається порожнім
    swap(*this, tmp);
    return *this; // старий блок звільнить деструктор tmp
}
