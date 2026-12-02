# Мінімальна версія CMake
cmake_minimum_required(VERSION 3.20)
# Назва проєкту, мова C++
project(library_catalog CXX)
# Стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Програма catalog збирається з двох файлів
add_executable(catalog src/main.cpp src/Book.cpp)
