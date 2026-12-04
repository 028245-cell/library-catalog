#pragma once

#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <utility>

// ЛР8: шаблон контейнера каталогу. Про фільми він нічого не знає:
// тип елемента T - параметр шаблону.
// Власне сховище: вказівник, розмір і місткість; правило п'яти.
template <typename T>
class Catalog {
    // Явна вимога до T: один зрозумілий рядок замість довгої помилки.
    static_assert(std::is_copy_constructible_v<T> ||
                      std::is_move_constructible_v<T>,
                  "Catalog<T>: T має бути копійовним "
                  "або переміщуваним");

public:
    Catalog() = default;

    // Деструктор: контейнер володіє масивом і звільняє його.
    ~Catalog() { delete[] data_; }

    // Копіювальний конструктор: глибока копія, свій масив.
    Catalog(const Catalog& other)
        : data_(other.capacity_ > 0 ? new T[other.capacity_] : nullptr),
          size_(other.size_), capacity_(other.capacity_) {
        for (std::size_t i = 0; i < size_; ++i) data_[i] = other.data_[i];
    }

    // Копіювальне присвоєння: копія й обмін (copy-and-swap, як у ЛР4).
    Catalog& operator=(const Catalog& other) {
        Catalog copy(other);
        swap(copy);
        return *this;
    }

    // Переміщувальний конструктор: забирає масив, джерело стає порожнім.
    Catalog(Catalog&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    // Переміщувальне присвоєння: те саме через тимчасовий об'єкт.
    Catalog& operator=(Catalog&& other) noexcept {
        Catalog tmp(std::move(other));
        swap(tmp);
        return *this;
    }

    void swap(Catalog& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    // Додавання: спершу перевіряємо місткість, потім записуємо.
    void add(const T& item) {
        if (size_ == capacity_) grow();
        data_[size_] = item;
        ++size_;
    }

    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }

    // Псевдоніми, як у стандартних контейнерах. Для суцільного масиву
    // найпростіший ітератор - звичайний вказівник.
    using value_type = T;
    using iterator = T*;
    using const_iterator = const T*;

    // begin()/end() у двох версіях: для циклу за діапазоном і алгоритмів.
    iterator begin() { return data_; }
    iterator end() { return data_ + size_; }
    const_iterator begin() const { return data_; }
    const_iterator end() const { return data_ + size_; }

    // Доступ з перевіркою індексу.
    const T& at(std::size_t i) const {
        if (i >= size_) throw std::out_of_range("Catalog::at: індекс поза межами");
        return data_[i];
    }

private:
    // Подвоєння місткості, починаючи з 4.
    void grow() {
        const std::size_t newCapacity = capacity_ == 0 ? 4 : capacity_ * 2;
        T* newData = new T[newCapacity];
        for (std::size_t i = 0; i < size_; ++i) newData[i] = std::move(data_[i]);
        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }

    T* data_ = nullptr;        // масив елементів
    std::size_t size_ = 0;     // скільки елементів додано
    std::size_t capacity_ = 0; // на скільки елементів виділено пам'ять
};
