#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include <stdexcept>
#include <type_traits>
#include <utility>

#include "actor_list.h"
#include "actor_list_v2.h"
#include "film.h"

// Ті самі тести для обох версій: змінюється лише ім'я типу.
template <typename T>
T makeList() {
    T list;
    list.add("Іван Миколайчук");
    list.add("Лариса Кадочникова");
    return list;
}

TEST_CASE_TEMPLATE("глибока копія", T, ActorList, ActorListV2) {
    T a = makeList<T>();
    T b = a;
    CHECK(b.size() == 2);
    CHECK(b.at(0) == "Іван Миколайчук");
    CHECK(b.at(1) == "Лариса Кадочникова");
}

TEST_CASE_TEMPLATE("незалежність копій", T, ActorList, ActorListV2) {
    T a = makeList<T>();
    T b = a;
    a.at(0) = "Інший актор";
    a.add("Ще один");
    CHECK(b.at(0) == "Іван Миколайчук");
    CHECK(b.size() == 2);
}

TEST_CASE_TEMPLATE("присвоєння копіюванням", T, ActorList, ActorListV2) {
    T a = makeList<T>();
    T b;
    b.add("Тетяна Бестаєва");
    b = a;
    CHECK(b.size() == 2);
    CHECK(b.at(1) == "Лариса Кадочникова");
    a.at(1) = "Інша актриса";
    CHECK(b.at(1) == "Лариса Кадочникова");
}

TEST_CASE_TEMPLATE("самоприсвоєння", T, ActorList, ActorListV2) {
    T a = makeList<T>();
    T& same = a;
    a = same;
    CHECK(a.size() == 2);
    CHECK(a.at(0) == "Іван Миколайчук");
}

TEST_CASE_TEMPLATE("переміщення з обнуленням джерела", T, ActorList,
                   ActorListV2) {
    T a = makeList<T>();
    T b(std::move(a));
    CHECK(b.size() == 2);
    CHECK(b.at(0) == "Іван Миколайчук");
    CHECK(a.size() == 0); // джерело живе, але порожнє
    a.add("Нове ім'я");   // і ним можна далі користуватися
    CHECK(a.size() == 1);
}

TEST_CASE_TEMPLATE("присвоєння переміщенням", T, ActorList, ActorListV2) {
    T a = makeList<T>();
    T b;
    b.add("Тетяна Бестаєва");
    b = std::move(a);
    CHECK(b.size() == 2);
    CHECK(a.size() == 0);
}

TEST_CASE_TEMPLATE("at() перевіряє межу", T, ActorList, ActorListV2) {
    T a = makeList<T>();
    CHECK_THROWS_AS(a.at(2), std::out_of_range);
}

TEST_CASE_TEMPLATE("переміщення noexcept", T, ActorList, ActorListV2) {
    CHECK(std::is_nothrow_move_constructible_v<T>);
    CHECK(std::is_nothrow_move_assignable_v<T>);
}

TEST_CASE("копія Film зберігає старих акторів") {
    Film a{"Тіні забутих предків", "Сергій Параджанов", 1965, 97};
    a.addActor("Іван Миколайчук");
    Film b = a;
    a.addActor("Лариса Кадочникова");
    CHECK(a.actors().size() == 2);
    CHECK(b.actors().size() == 1);
}
