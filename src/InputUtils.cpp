#include "InputUtils.h"
#include "Errors.h"

#include <istream>
#include <limits>
#include <ostream>

namespace {
// Рядок порожній або лише з пробілів
bool isBlank(const std::string& text) {
    return text.find_first_not_of(" \t\r") == std::string::npos;
}
} // namespace

// Ціле число з діапазону [lo, hi]; хвіст рядка після числа теж перевіряється.
int readInt(std::istream& is, std::ostream& os, const std::string& prompt, int lo, int hi) {
    for (;;) {
        os << prompt;
        int value = 0;
        if (is >> value) {
            std::string rest;
            std::getline(is, rest); // забираємо решту рядка разом із '\n'
            if (!isBlank(rest)) {
                os << "зайві символи після числа: " << rest << '\n';
            } else if (value < lo || value > hi) {
                os << "число має бути від " << lo << " до " << hi << '\n';
            } else {
                return value;
            }
            continue;
        }
        if (is.eof()) {
            throw InputClosed(); // даних більше не буде, повторювати запит безглуздо
        }
        is.clear(); // знімаємо failbit, інакше кожне наступне >> одразу відмовить
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // викидаємо хибний рядок
        os << "потрібне ціле число\n";
    }
}

// Дробове число, та сама схема, що й у readInt, без діапазону.
double readDouble(std::istream& is, std::ostream& os, const std::string& prompt) {
    for (;;) {
        os << prompt;
        double value = 0;
        if (is >> value) {
            std::string rest;
            std::getline(is, rest);
            if (isBlank(rest)) {
                return value;
            }
            os << "зайві символи після числа: " << rest << '\n';
            continue;
        }
        if (is.eof()) {
            throw InputClosed();
        }
        is.clear();
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        os << "потрібне число\n";
    }
}

// Цілий рядок, у якому є хоч один непробільний символ.
std::string readNonEmptyLine(std::istream& is, std::ostream& os, const std::string& prompt) {
    std::string line;
    for (;;) {
        os << prompt;
        if (!std::getline(is, line)) {
            throw InputClosed();
        }
        if (!isBlank(line)) {
            return line;
        }
        os << "рядок не може бути порожнім\n";
    }
}

// Пункт меню: рядок рівно з одного символу з переліку valid.
char readMenuChoice(std::istream& is, std::ostream& os, const std::string& valid) {
    std::string line;
    for (;;) {
        os << "ваш вибір: ";
        if (!std::getline(is, line)) {
            throw InputClosed();
        }
        if (line.size() == 1 && valid.find(line[0]) != std::string::npos) {
            return line[0];
        }
        os << "немає такого пункту: \"" << line << "\"\n";
    }
}
