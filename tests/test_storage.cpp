#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"

#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

#include "BinaryIO.h"
#include "CatalogStorage.h"
#include "Errors.h"
#include "doc_series.h"
#include "film.h"
#include "library.h"

TEST_CASE("примітиви: числа й рядок з кирилицею читаються назад") {
    std::stringstream ss;
    writeU16(ss, 1930);
    writeU32(ss, 4000000000u);
    writeU64(ss, 1234567890123u);
    writeDouble(ss, 25.5);
    writeString(ss, "Тіні забутих предків");
    CHECK(readU16(ss) == 1930);
    CHECK(readU32(ss) == 4000000000u);
    CHECK(readU64(ss) == 1234567890123u);
    CHECK(readDouble(ss) == 25.5);
    CHECK(readString(ss) == "Тіні забутих предків");
}

TEST_CASE("примітиви: обірваний потік дає StorageError") {
    std::stringstream ss;
    writeU32(ss, 7);
    std::stringstream cut(ss.str().substr(0, 3)); // лише 3 байти з 4
    CHECK_THROWS_AS(readU32(cut), StorageError);
}

TEST_CASE("примітиви: довжина рядка більша за залишок дає StorageError") {
    std::stringstream ss;
    writeU32(ss, 1000); // заявлено 1000 байтів
    ss << "Земля";      // а є лише 10
    CHECK_THROWS_AS(readString(ss), StorageError);
}

// Запис у рядковий потік і читання назад через фабрику, як у файлі
static std::unique_ptr<LibraryItem> roundTrip(const LibraryItem& item) {
    std::stringstream ss;
    item.serialize(ss);
    auto restored = makeItem(readU16(ss));
    restored->deserialize(ss);
    return restored;
}

TEST_CASE("круговий тест: фільм") {
    Film original("Тіні забутих предків", "Сергій Параджанов", 1965, 97, "F-002");
    original.setMedium("Blu-ray");
    const auto restored = roundTrip(original);
    const auto& film = dynamic_cast<const Film&>(*restored);
    CHECK(film.id() == original.id());
    CHECK(film.title() == original.title());
    CHECK(film.director() == original.director());
    CHECK(film.year() == original.year());
    CHECK(film.durationMin() == original.durationMin());
    CHECK(film.medium() == original.medium());
}

TEST_CASE("круговий тест: документальний серіал") {
    const DocSeries original("D-001", "Таємниці Карпат", 2021, 6);
    const auto restored = roundTrip(original);
    const auto& series = dynamic_cast<const DocSeries&>(*restored);
    CHECK(series.id() == original.id());
    CHECK(series.title() == original.title());
    CHECK(series.year() == original.year());
    CHECK(series.episodes() == original.episodes());
}

TEST_CASE("фабрика: невідомий тег дає StorageError") {
    CHECK_THROWS_AS(makeItem(99), StorageError);
}

// Шлях у тимчасовій теці системи
static std::string tempPath(const std::string& name) {
    return (std::filesystem::temp_directory_path() / name).string();
}

// Увесь файл як рядок байтів
static std::string readFile(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

static Library threeFilms() {
    Library lib;
    lib.add(std::make_unique<Film>("Земля", "Олександр Довженко", 1930, 75, "F-001"));
    lib.add(std::make_unique<Film>("Атлантида", "Валентин Васянович", 2019, 106, "F-003"));
    lib.add(std::make_unique<Film>("Памфір", "Дмитро Сухолиткий-Собчук", 2022, 102, "F-008"));
    return lib;
}

// Запис для тесту атомарності: serialize завжди кидає
class Failing final : public LibraryItem {
public:
    Failing() : LibraryItem{"X-003", "Збій", 2026} {}
    std::string describe() const override { return "збій"; }
    int viewingMinutes() const override { return 1; }
    double dailyRent() const override { return 1.0; }
    Failing* clone() const override { return new Failing(*this); }
    void serialize(std::ostream&) const override { throw std::runtime_error("збій запису"); }
    void deserialize(std::istream&) override {}
    std::uint16_t typeTag() const override { return 0; }
};

TEST_CASE("атомарність: виняток із serialize третього елемента лишає старий файл") {
    const std::string path = tempPath("lr12_atomic.dat");
    const CatalogStorage storage;
    storage.save(threeFilms(), path);
    const std::string before = readFile(path);
    Library broken;
    broken.add(std::make_unique<Film>("Кіборги", "Ахтем Сеітаблаєв", 2017, 113, "F-005"));
    broken.add(std::make_unique<Film>("Відблиск", "Валентин Васянович", 2021, 125, "F-006"));
    broken.add(std::make_unique<Failing>());
    CHECK_THROWS_AS(storage.save(broken, path), StorageError);
    CHECK(readFile(path) == before);
    CHECK_FALSE(std::filesystem::exists(path + ".tmp"));
}

// Записи каталогу в байтах формату файлу: однакові байти - однакові каталоги
static std::string bytesOf(const Library& lib) {
    std::stringstream ss;
    for (const auto& item : lib) item->serialize(ss);
    return ss.str();
}

// Замінити вміст файлу заданими байтами
static void writeFile(const std::string& path, const std::string& bytes) {
    std::ofstream out(path, std::ios::binary);
    out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
}

TEST_CASE("завантаження коректного файлу дає той самий каталог") {
    const std::string path = tempPath("lr12_load.dat");
    const CatalogStorage storage;
    const Library saved = threeFilms();
    storage.save(saved, path);
    Library loaded;
    storage.load(loaded, path);
    CHECK(loaded.size() == saved.size());
    CHECK(bytesOf(loaded) == bytesOf(saved));
}

TEST_CASE("обірваний файл: StorageError, розмір каталогу не змінився") {
    const std::string path = tempPath("lr12_cut.dat");
    const CatalogStorage storage;
    storage.save(threeFilms(), path);
    const std::string bytes = readFile(path);
    writeFile(path, bytes.substr(0, bytes.size() - 5)); // без останніх 5 байтів
    Library lib;
    lib.add(std::make_unique<Film>("Кіборги", "Ахтем Сеітаблаєв", 2017, 113, "F-005"));
    CHECK_THROWS_AS(storage.load(lib, path), StorageError);
    CHECK(lib.size() == 1);
}

// Каталог із n фільмів з різними полями
static Library manyFilms(int n) {
    Library lib;
    for (int i = 1; i <= n; ++i) {
        const std::string number = std::to_string(i);
        lib.add(std::make_unique<Film>("Фільм " + number, "Режисер " + number, 2000 + i, 60 + i,
                                       "F-" + std::to_string(100 + i)));
    }
    return lib;
}

TEST_CASE("круговий тест каталогу з 0, 1 і 20 фільмів") {
    const std::string path = tempPath("lr12_many.dat");
    const CatalogStorage storage;
    for (int n : {0, 1, 20}) {
        const Library saved = manyFilms(n);
        storage.save(saved, path);
        Library loaded = threeFilms();
        storage.load(loaded, path);
        CHECK(loaded.size() == saved.size());
        CHECK(bytesOf(loaded) == bytesOf(saved));
    }
}

TEST_CASE("фільм і серіал в одному файлі: типи й обидва індекси після завантаження") {
    const std::string path = tempPath("lr12_mixed.dat");
    const CatalogStorage storage;
    Library saved = threeFilms();
    saved.add(std::make_unique<DocSeries>("D-001", "Таємниці Карпат", 2021, 6));
    storage.save(saved, path);
    Library loaded;
    storage.load(loaded, path);
    CHECK(dynamic_cast<const DocSeries*>(&loaded.at(3)) != nullptr);
    CHECK(loaded.getById("D-001").title() == "Таємниці Карпат"); // індекс за кодом
    CHECK(loaded.groupByDirector().size() == 3);                  // індекс за режисером
}

TEST_CASE("рядки з кирилицею й роздільниками всередині переживають файл") {
    const std::string path = tempPath("lr12_text.dat");
    const CatalogStorage storage;
    Library saved;
    auto film = std::make_unique<Film>("Земля; \"Арсенал\",\tтом 1\nчастина 2", "Олександр Довженко",
                                       1930, 75, "F-001");
    film->setMedium("цифровий, 4K");
    saved.add(std::move(film));
    storage.save(saved, path);
    Library loaded;
    storage.load(loaded, path);
    CHECK(loaded.at(0).title() == "Земля; \"Арсенал\",\tтом 1\nчастина 2");
    CHECK(bytesOf(loaded) == bytesOf(saved));
}

// Кожен SUBCASE псує коректний файл по-своєму; далі спільна перевірка відмови
TEST_CASE("пошкоджений файл: StorageError, каталог не змінився") {
    const std::string path = tempPath("lr12_broken.dat");
    const CatalogStorage storage;
    storage.save(threeFilms(), path);
    std::string bytes = readFile(path);
    SUBCASE("чужа сигнатура") { bytes.replace(0, 4, "ZIP!"); }
    SUBCASE("версія з майбутнього") { bytes[4] = 2; }
    SUBCASE("обірваний файл") { bytes.resize(bytes.size() / 2); }
    SUBCASE("лічильник більший за кількість записів") { bytes[6] = 4; }
    SUBCASE("лічильник менший за кількість записів") { bytes[6] = 2; }
    SUBCASE("неправдоподібна довжина рядка") { bytes.replace(12, 4, "\xff\xff\xff\x7f"); }
    writeFile(path, bytes);
    Library lib = manyFilms(2);
    const std::string before = bytesOf(lib);
    CHECK_THROWS_AS(storage.load(lib, path), StorageError);
    CHECK(lib.size() == 2);
    CHECK(bytesOf(lib) == before);
}
