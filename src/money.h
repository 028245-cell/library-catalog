#pragma once

// Вартість оренди копії фільму на добу. Сума зберігається в копійках.
class Money {
public:
    explicit Money(long long hryvnias = 0, int cents = 0)
        : cents_(hryvnias * 100 + cents) {}

    long long hryvnias() const { return cents_ / 100; }
    int cents() const { return static_cast<int>(cents_ % 100); }
    long long total() const { return cents_; }

    // Складені присвоєння - члени: змінюють лівий операнд, уся логіка тут.
    Money& operator+=(const Money& other) { cents_ += other.cents_; return *this; }
    Money& operator-=(const Money& other) { cents_ -= other.cents_; return *this; }
    Money& operator*=(int k) { cents_ *= k; return *this; }

    // Унарний мінус - член: один операнд, і це завжди Money.
    Money operator-() const { Money r = *this; r.cents_ = -r.cents_; return r; }

private:
    long long cents_ = 0;
};

// Бінарні оператори - вільні функції: копія, складене присвоєння, повернення.
inline Money operator+(Money left, const Money& right) { left += right; return left; }
inline Money operator-(Money left, const Money& right) { left -= right; return left; }
inline Money operator*(Money left, int k) { left *= k; return left; }
inline Money operator*(int k, Money right) { right *= k; return right; }

// Порівняння - вільні функції; решта чотири виражені через == і <.
inline bool operator==(const Money& a, const Money& b) { return a.total() == b.total(); }
inline bool operator<(const Money& a, const Money& b) { return a.total() < b.total(); }
inline bool operator!=(const Money& a, const Money& b) { return !(a == b); }
inline bool operator>(const Money& a, const Money& b) { return b < a; }
inline bool operator<=(const Money& a, const Money& b) { return !(b < a); }
inline bool operator>=(const Money& a, const Money& b) { return !(a < b); }

// Потокові оператори - вільні функції: лівий операнд є потоком.
#include <iosfwd>
std::ostream& operator<<(std::ostream& os, const Money& m);
std::istream& operator>>(std::istream& is, Money& m);
