#pragma once

#include "Errors.h"
#include <string>
#include <utility>

// Глядач фільмотеки з абонементом.
//
// Інваріант Viewer:
// 1. name_ не порожнє;
// 2. cardId_ >= 0 (0 - абонемент ще не видано) і не змінюється;
// 3. watched_ >= 0.
class Viewer {
public:
    // Делегувальні конструктори ведуть до повного.
    Viewer() : Viewer("Невідомий глядач", 0) {}
    explicit Viewer(std::string name) : Viewer(std::move(name), 0) {}
    Viewer(std::string name, int cardId)
        : name_(std::move(name)), cardId_(cardId) {
        if (name_.empty()) {
            throw InvalidRecord("глядач", name_);
        }
        if (cardId_ < 0) {
            throw InvalidRecord("абонемент", std::to_string(cardId_));
        }
    }

    const std::string& name() const { return name_; }
    int cardId() const { return cardId_; }
    bool hasCard() const { return cardId_ > 0; }
    int watched() const { return watched_; }
    void markWatched() { ++watched_; }

private:
    std::string name_;
    const int cardId_; // номер абонемента видається один раз
    int watched_ = 0;  // скільки фільмів переглянуто
};
