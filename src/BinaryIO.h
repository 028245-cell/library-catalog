#pragma once

#include <cstdint>
#include <istream>
#include <ostream>
#include <string>

#include "Errors.h"

// ЛР12: примітиви двійкового вводу-виводу. reinterpret_cast є лише тут.
// Числа - типи фіксованої ширини в порядку байтів машини,
// рядок - довжина std::uint32_t, далі байти без завершального нуля.

// Сирі байти числа як є
template <typename T>
void writeRaw(std::ostream& os, T value) {
    os.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

// Стан потоку перевіряється одразу після read
template <typename T>
T readRaw(std::istream& is) {
    T value{};
    is.read(reinterpret_cast<char*>(&value), sizeof(value));
    if (!is) {
        throw StorageError("файл обірвано на числовому полі");
    }
    return value;
}

inline void writeU16(std::ostream& os, std::uint16_t value) { writeRaw(os, value); }
inline void writeU32(std::ostream& os, std::uint32_t value) { writeRaw(os, value); }
inline void writeU64(std::ostream& os, std::uint64_t value) { writeRaw(os, value); }
inline void writeDouble(std::ostream& os, double value) { writeRaw(os, value); }

inline std::uint16_t readU16(std::istream& is) { return readRaw<std::uint16_t>(is); }
inline std::uint32_t readU32(std::istream& is) { return readRaw<std::uint32_t>(is); }
inline std::uint64_t readU64(std::istream& is) { return readRaw<std::uint64_t>(is); }
inline double readDouble(std::istream& is) { return readRaw<double>(is); }

inline void writeString(std::ostream& os, const std::string& s) {
    writeU32(os, static_cast<std::uint32_t>(s.size()));
    os.write(s.data(), static_cast<std::streamsize>(s.size()));
}

// Скільки байтів лишилося від поточної позиції до кінця потоку
inline std::streamoff bytesLeft(std::istream& is) {
    const std::streampos pos = is.tellg();
    is.seekg(0, std::ios::end);
    const std::streampos end = is.tellg();
    is.seekg(pos);
    return end - pos;
}

// Довжину перевіряємо до виділення пам'яті: зіпсоване поле може дати 4 ГБ
inline std::string readString(std::istream& is) {
    const std::uint32_t size = readU32(is);
    if (size > bytesLeft(is)) {
        throw StorageError("довжина рядка більша за залишок файлу: " + std::to_string(size));
    }
    std::string s(size, '\0');
    is.read(s.data(), size);
    if (!is) {
        throw StorageError("файл обірвано на рядку");
    }
    return s;
}
