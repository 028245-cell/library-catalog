#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

#include "Catalog.h"
#include "Errors.h"
#include "actor_list.h"
#include "film.h"
#include "library.h"

// ЛР10 крок 6: обіцянки noexcept перевіряються ще під час компіляції
static_assert(std::is_nothrow_move_constructible<ActorList>::value, "переміщення ActorList має бути noexcept");
static_assert(std::is_nothrow_move_assignable<ActorList>::value, "присвоєння переміщенням ActorList має бути noexcept");
static_assert(std::is_nothrow_swappable<ActorList>::value, "swap для ActorList має бути noexcept");
static_assert(std::is_nothrow_move_constructible<Catalog<Film>>::value, "переміщення Catalog має бути noexcept");
static_assert(std::is_nothrow_move_constructible<Library>::value, "переміщення Library має бути noexcept");
static_assert(std::is_nothrow_move_assignable<Library>::value, "присвоєння переміщенням Library має бути noexcept");
