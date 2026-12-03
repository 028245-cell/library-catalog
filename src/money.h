#pragma once

// Вартість оренди копії фільму на добу. Сума зберігається в копійках.
class Money {
public:
    explicit Money(long long hryvnias = 0, int cents = 0)
        : cents_(hryvnias * 100 + cents) {}

    long long hryvnias() const { return cents_ / 100; }
    int cents() const { return static_cast<int>(cents_ % 100); }
    long long total() const { return cents_; }

private:
    long long cents_ = 0;
};
