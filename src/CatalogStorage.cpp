#include "CatalogStorage.h"

#include <cstdint>
#include <fstream>
#include <string_view>

#include "BinaryIO.h"
#include "Errors.h"

namespace {
constexpr std::string_view kSignature = "LIBR";
constexpr std::uint16_t kVersion = 1;
} // namespace

// Кількість записів стає відомою лише після тіла, тому в заголовок
// спершу пишемо 0, а наприкінці повертаємося й переписуємо лічильник.
void CatalogStorage::save(const Library& lib, const std::string& path) const {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) {
        throw StorageError("не вдалося відкрити для запису: " + path);
    }
    out.write(kSignature.data(), kSignature.size());
    writeU16(out, kVersion);
    const std::streampos countPos = out.tellp();
    writeU32(out, 0); // місце під лічильник
    std::uint32_t written = 0;
    for (const auto& item : lib) {
        item->serialize(out);
        ++written;
    }
    out.seekp(countPos); // повертаємося в заголовок
    writeU32(out, written);
    out.seekp(0, std::ios::end); // і знову в кінець
}
