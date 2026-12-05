#pragma once

#include <stdexcept>
#include <string>

// ЛР10: спільний корінь усіх винятків каталогу фільмотеки
class LibraryError : public std::runtime_error {
public:
    explicit LibraryError(const std::string& text) : std::runtime_error(text) {}
};

// Немає фільму із заданим кодом
class FilmNotFound : public LibraryError {
public:
    explicit FilmNotFound(const std::string& id)
        : LibraryError("немає фільму з кодом " + id), id_(id) {}
    const std::string& id() const noexcept { return id_; }

private:
    std::string id_;
};

// Поле запису поза допустимими межами (тривалість, рік, назва тощо)
class InvalidRecord : public LibraryError {
public:
    InvalidRecord(const std::string& field, const std::string& value)
        : LibraryError("некоректне поле " + field + ": " + value), field_(field), value_(value) {}
    const std::string& field() const noexcept { return field_; }
    const std::string& value() const noexcept { return value_; }

private:
    std::string field_;
    std::string value_;
};

// Пошкоджений рядок файлу каталогу
class StorageError : public LibraryError {
public:
    StorageError(int line, const std::string& text)
        : LibraryError("пошкоджений файл каталогу, рядок " + std::to_string(line) + ": " + text),
          line_(line) {}
    // ЛР12: пошкоджений двійковий файл, номера рядка немає
    explicit StorageError(const std::string& text) : LibraryError(text), line_(0) {}
    int line() const noexcept { return line_; }

private:
    int line_;
};

// Код уже є в каталозі
class DuplicateId : public LibraryError {
public:
    explicit DuplicateId(const std::string& id)
        : LibraryError("код уже є в каталозі: " + id), id_(id) {}
    const std::string& id() const noexcept { return id_; }

private:
    std::string id_;
};

// ЛР11: вхідний потік закрито (Ctrl+D або кінець файлу), повторювати запит безглуздо
class InputClosed : public LibraryError {
public:
    InputClosed() : LibraryError("вхідний потік закрито") {}
};
