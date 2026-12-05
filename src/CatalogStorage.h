#pragma once

#include <string>

#include "library.h"

// ЛР12: збереження каталогу у двійковий файл, формат - docs/format.md
class CatalogStorage {
public:
    void save(const Library& lib, const std::string& path) const;
    void load(Library& lib, const std::string& path) const; // сильна гарантія
};
