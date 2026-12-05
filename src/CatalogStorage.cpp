#include "CatalogStorage.h"

#include <cstdint>
#include <exception>
#include <filesystem>
#include <fstream>
#include <string_view>
#include <system_error>

#include "BinaryIO.h"
#include "Errors.h"

namespace {
constexpr std::string_view kSignature = "LIBR";
constexpr std::uint16_t kVersion = 1;

// Заголовок і всі записи у файл path. Кількість записів стає відомою лише після
// тіла, тому в заголовок спершу пишемо 0, а наприкінці переписуємо лічильник.
void writeCatalog(const Library& lib, const std::string& path) {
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
    out.flush();
    out.close(); // до rename файл має бути закритий
    if (!out) {
        throw StorageError("помилка запису: " + path);
    }
}
} // namespace

// Пишемо поруч у path.tmp і лише після успіху підміняємо ним старий файл.
// За будь-якої відмови tmp видаляється, а старий каталог лишається на місці.
void CatalogStorage::save(const Library& lib, const std::string& path) const {
    const std::string tmpPath = path + ".tmp";
    try {
        writeCatalog(lib, tmpPath);
        std::filesystem::rename(tmpPath, path); // атомарна заміна
    } catch (const std::exception& e) {
        std::error_code ec;
        std::filesystem::remove(tmpPath, ec); // версія без винятку: один уже летить
        throw StorageError("каталог не збережено: " + std::string(e.what()));
    }
}

// Записи читаються в тимчасовий вектор і лише після всіх перевірок замінюють
// вміст каталогу. На будь-якій відмові - StorageError, lib не змінюється.
void CatalogStorage::load(Library& lib, const std::string& path) const {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        throw StorageError("не вдалося відкрити для читання: " + path);
    }
    std::string signature(kSignature.size(), '\0');
    in.read(signature.data(), signature.size());
    if (!in || signature != kSignature) {
        throw StorageError("це не файл каталогу: " + path);
    }
    const std::uint16_t version = readU16(in);
    if (version > kVersion) {
        throw StorageError("версія формату " + std::to_string(version) +
                           " новіша за відому програмі " + std::to_string(kVersion));
    }
    const std::uint32_t count = readU32(in);
    if (count > bytesLeft(in)) { // кожен запис займає більше одного байта
        throw StorageError("лічильник записів більший за розмір файлу: " + std::to_string(count));
    }
    std::vector<std::unique_ptr<LibraryItem>> loaded;
    loaded.reserve(count);
    for (std::uint32_t i = 0; i < count; ++i) {
        auto item = makeItem(readU16(in)); // кине на чужому тезі
        item->deserialize(in);
        loaded.push_back(std::move(item));
    }
    in.get(); // після останнього запису має бути кінець файлу
    if (!in.eof()) {
        throw StorageError("після " + std::to_string(count) + " записів у файлі лишилися зайві байти");
    }
    lib.replaceAll(std::move(loaded)); // точка коміту
}
