#pragma once

#include <iosfwd>
#include <string>

// ЛР11: безпечне введення. Потоки приходять параметрами, консоль тут не згадується.
// Кожна функція повторює запит, доки ввід не стане коректним; якщо вхідний потік
// закінчився, кидає InputClosed.
int readInt(std::istream& is, std::ostream& os, const std::string& prompt, int lo, int hi);
double readDouble(std::istream& is, std::ostream& os, const std::string& prompt);
std::string readNonEmptyLine(std::istream& is, std::ostream& os, const std::string& prompt);
char readMenuChoice(std::istream& is, std::ostream& os, const std::string& valid);
