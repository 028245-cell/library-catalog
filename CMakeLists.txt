cmake_minimum_required(VERSION 3.20)
project(library_catalog CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Попередження для всіх цілей проєкту
add_compile_options(-Wall -Wextra -Wpedantic)

# Санітайзери - окремою конфігурацією: -DENABLE_SANITIZERS=ON
option(ENABLE_SANITIZERS "Build with ASan and UBSan" OFF)
if(ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined
                        -fno-omit-frame-pointer -g)
    add_link_options(-fsanitize=address,undefined)
endif()

# Клас Film окремою бібліотекою: її використовують усі програми
add_library(film_lib src/film.cpp src/actor_list.cpp src/LibraryItem.cpp src/doc_series.cpp src/Catalog.h src/Errors.h src/InputUtils.cpp src/BinaryIO.h)
target_include_directories(film_lib PUBLIC src)

add_executable(catalog src/main.cpp src/Book.cpp)
target_link_libraries(catalog PRIVATE film_lib)

# ЛР3: демонстрація часу життя об'єктів
add_executable(lifetime_demo src/lifetime_demo.cpp)
target_link_libraries(lifetime_demo PRIVATE film_lib)

# Тести (doctest)
enable_testing()
add_executable(film_test tests/film_test.cpp)
target_include_directories(film_test SYSTEM PRIVATE third_party)
target_link_libraries(film_test PRIVATE film_lib)
add_test(NAME film_test COMMAND film_test)

# ЛР4: демонстрація класу-власника ActorList
add_executable(actors_demo src/actors_demo.cpp)
target_link_libraries(actors_demo PRIVATE film_lib)

# ЛР4: тести обох версій ActorList
add_executable(actor_test tests/actor_list_test.cpp)
target_include_directories(actor_test SYSTEM PRIVATE third_party)
target_link_libraries(actor_test PRIVATE film_lib)
add_test(NAME actor_test COMMAND actor_test)

# ЛР5: перевантаження операторів
add_executable(lab05 src/money.cpp src/lab05_main.cpp)
target_sources(lab05 PRIVATE src/library.cpp)
target_link_libraries(lab05 PRIVATE film_lib)

# ЛР5: тести операторів
add_executable(operators_test tests/test_operators.cpp src/money.cpp)
target_include_directories(operators_test SYSTEM PRIVATE third_party)
target_link_libraries(operators_test PRIVATE film_lib)
add_test(NAME operators_test COMMAND operators_test)

# ЛР6: ієрархія успадкування
add_executable(lab06 src/lab06_main.cpp)
target_link_libraries(lab06 PRIVATE film_lib)
target_sources(lab06 PRIVATE src/library.cpp)

# ЛР6: тести ієрархії
add_executable(hierarchy_test tests/test_hierarchy.cpp src/library.cpp)
target_include_directories(hierarchy_test SYSTEM PRIVATE third_party)
target_link_libraries(hierarchy_test PRIVATE film_lib)
add_test(NAME hierarchy_test COMMAND hierarchy_test)

# ЛР7: поліморфізм і абстрактний інтерфейс
add_executable(lab07 src/lab07_main.cpp)
target_link_libraries(lab07 PRIVATE film_lib)
target_sources(lab07 PRIVATE src/library.cpp)

# ЛР7: тести поліморфізму
add_executable(polymorphism_test tests/test_polymorphism.cpp src/library.cpp)
target_include_directories(polymorphism_test SYSTEM PRIVATE third_party)
target_link_libraries(polymorphism_test PRIVATE film_lib)
add_test(NAME polymorphism_test COMMAND polymorphism_test)

# ЛР8: шаблони
add_executable(lab08 src/lab08_main.cpp)
target_link_libraries(lab08 PRIVATE film_lib)

# ЛР8: тести шаблонів
add_executable(templates_test tests/test_templates.cpp)
target_include_directories(templates_test SYSTEM PRIVATE third_party)
target_link_libraries(templates_test PRIVATE film_lib)
add_test(NAME templates_test COMMAND templates_test)

# ЛР9: стандартна бібліотека
add_executable(lab09 src/lab09_main.cpp src/library.cpp)
target_link_libraries(lab09 PRIVATE film_lib)

# ЛР9: тести алгоритмів STL
add_executable(stl_test tests/test_stl.cpp src/library.cpp)
target_include_directories(stl_test SYSTEM PRIVATE third_party)
target_link_libraries(stl_test PRIVATE film_lib)
add_test(NAME stl_test COMMAND stl_test)

# ЛР10: винятки й гарантії безпеки
add_executable(lab10 src/lab10_main.cpp src/library.cpp)
target_link_libraries(lab10 PRIVATE film_lib)

# ЛР10: тести поведінки при винятках
add_executable(exceptions_test tests/test_exceptions.cpp src/library.cpp)
target_include_directories(exceptions_test SYSTEM PRIVATE third_party)
target_link_libraries(exceptions_test PRIVATE film_lib)
add_test(NAME exceptions_test COMMAND exceptions_test)

# ЛР11: тести введення-виведення
add_executable(io_test tests/test_io.cpp)
target_include_directories(io_test SYSTEM PRIVATE third_party)
target_link_libraries(io_test PRIVATE film_lib)
add_test(NAME io_test COMMAND io_test)

# ЛР11: меню зі стійким до хибного вводу введенням
add_executable(lab11 src/lab11_main.cpp src/library.cpp)
target_link_libraries(lab11 PRIVATE film_lib)

# ЛР12: тести зберігання
add_executable(storage_test tests/test_storage.cpp src/CatalogStorage.cpp src/library.cpp)
target_include_directories(storage_test SYSTEM PRIVATE third_party)
target_link_libraries(storage_test PRIVATE film_lib)
add_test(NAME storage_test COMMAND storage_test)

# ЛР12: збереження й відновлення каталогу
add_executable(lab12 src/lab12_main.cpp src/CatalogStorage.cpp src/library.cpp)
target_link_libraries(lab12 PRIVATE film_lib)
