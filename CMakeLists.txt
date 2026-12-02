cmake_minimum_required(VERSION 3.20)
project(library_catalog CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Попередження й санітайзери для всіх цілей проєкту
add_compile_options(-Wall -Wextra -fsanitize=address,undefined
                    -fno-omit-frame-pointer)
add_link_options(-fsanitize=address,undefined)

# Клас Film окремою бібліотекою: її використовують і програма, і тести
add_library(film_lib src/film.cpp)
target_include_directories(film_lib PUBLIC src)

add_executable(catalog src/main.cpp src/Book.cpp)
target_link_libraries(catalog PRIVATE film_lib)

# Тести (doctest)
enable_testing()
add_executable(film_test tests/film_test.cpp)
target_include_directories(film_test SYSTEM PRIVATE third_party)
target_link_libraries(film_test PRIVATE film_lib)
add_test(NAME film_test COMMAND film_test)
