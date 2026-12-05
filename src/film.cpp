#include "film.h"
#include "Errors.h"
#include <iostream>
#include <utility>

namespace {
// Межі, що використовуються в інваріанті та в перевірках.
constexpr int kMinYear = 1888;
constexpr int kMaxYear = 2026;
constexpr int kMinDuration = 1;
constexpr int kMaxDuration = 600;
} // namespace

int Film::licensesInUse() const {
    return totalLicenses_ - availableLicenses_;
}

bool Film::isAvailable() const {
    return availableLicenses_ > 0;
}

std::string Film::durationText() const {
    const int hours = durationMin_ / 60;
    const int minutes = durationMin_ % 60;
    std::string text = std::to_string(hours) + ":";
    if (minutes < 10) {
        text += "0"; // 1:05, а не 1:5
    }
    return text + std::to_string(minutes);
}

// ЛР6: isValidName() і setTitle() перенесено в LibraryItem.

bool Film::checkInvariant() const {
    return isValidName(title()) &&                         // пункт 1
           (director_.empty() || isValidName(director_)) && // пункт 2
           year() >= kMinYear && year() <= kMaxYear &&      // пункт 3
           durationMin_ >= kMinDuration &&                  // пункт 4
           durationMin_ <= kMaxDuration &&
           totalLicenses_ >= 0 &&                           // пункт 5
           availableLicenses_ >= 0 &&                       // пункт 6
           availableLicenses_ <= totalLicenses_;
}

void Film::setDirector(const std::string& director) {
    if (!isValidName(director)) {
        throw InvalidRecord("режисер", director);
    }
    director_ = director;
}

void Film::setDuration(int minutes) {
    if (minutes < kMinDuration || minutes > kMaxDuration) {
        throw InvalidRecord("тривалість", std::to_string(minutes));
    }
    durationMin_ = minutes;
}

void Film::addLicenses(int n) {
    if (n <= 0) {
        throw InvalidRecord("ліцензії", std::to_string(n));
    }
    totalLicenses_ += n;
    availableLicenses_ += n;
}

bool Film::issueLicense() {
    if (availableLicenses_ <= 0) {
        return false;
    }
    --availableLicenses_;
    return true;
}

bool Film::returnLicense() {
    if (availableLicenses_ >= totalLicenses_) {
        return false;
    }
    ++availableLicenses_;
    return true;
}

// ===== ЛР3: конструктори, деструктор, журнал часу життя =====

namespace {
// Лічильник живих об'єктів Film для журналу часу життя.
int gLive = 0;
} // namespace

// Делегувальний: порожній, але коректний фільм.
Film::Film() : Film("Без назви", "", kMinYear, kMinDuration) {}

// Делегувальний: відома лише назва.
Film::Film(std::string title)
    : Film(std::move(title), "", kMinYear, kMinDuration) {}

int Film::liveCount() {
    return gLive;
}

// Головний конструктор: першою в списку ініціалізації створюється база
// LibraryItem (вона перевіряє назву й рік), далі власні поля Film.
Film::Film(std::string title, std::string director, int year, int durationMin,
           std::string id)
    : LibraryItem{std::move(id), std::move(title), year},
      director_(std::move(director)),
      durationMin_(durationMin) {
    if (!director_.empty() && !isValidName(director_)) {
        throw InvalidRecord("режисер", director_);
    }
    if (durationMin_ < kMinDuration || durationMin_ > kMaxDuration) {
        throw InvalidRecord("тривалість", std::to_string(durationMin_));
    }
    ++gLive;
    // this->title(): параметр title ховає метод бази
    std::clog << "ctor " << this->title() << " live=" << gLive << '\n';
}

// Копіювальний: копіює базу й усі поля, теж пише в журнал.
Film::Film(const Film& other)
    : LibraryItem(other),
      director_(other.director_),
      durationMin_(other.durationMin_),
      totalLicenses_(other.totalLicenses_),
      availableLicenses_(other.availableLicenses_),
      actors_(other.actors_) {
    ++gLive;
    std::clog << "copy " << title() << " live=" << gLive << '\n';
}

Film::~Film() {
    --gLive;
    std::clog << "dtor " << title() << " live=" << gLive << '\n';
}

// ===== ЛР5: виведення фільму =====
#include <iomanip>

// ЛР11: код, назва, режисер, рік і хвилини через пробіл; текстові поля
// через std::quoted, щоб пробіли й лапки пережили читання назад.
// Кінець рядка не виводимо: його ставить той, хто викликає.
std::ostream& operator<<(std::ostream& os, const Film& f) {
    return os << std::quoted(f.id()) << ' ' << std::quoted(f.title()) << ' '
              << std::quoted(f.director()) << ' ' << f.year() << ' ' << f.durationMin();
}

namespace {
// Семантична перевірка полів фільму: порожній рядок, якщо все гаразд, інакше причина.
std::string fieldError(const std::string& id, const std::string& title,
                       const std::string& director, int year, int minutes) {
    if (id.empty()) return "порожній код";
    if (!LibraryItem::isValidName(title)) return "некоректна назва";
    if (!director.empty() && !LibraryItem::isValidName(director)) return "некоректний режисер";
    if (year < kMinYear || year > kMaxYear) return "рік поза межами: " + std::to_string(year);
    if (minutes < kMinDuration || minutes > kMaxDuration)
        return "тривалість поза межами: " + std::to_string(minutes);
    return "";
}
} // namespace

// ЛР11: читаємо ті самі поля в тому самому порядку, що й operator<<, у локальні
// змінні. Фільм змінюється лише в точці коміту, після всіх перевірок.
std::istream& operator>>(std::istream& is, Film& f) {
    std::string id, title, director;
    int year = 0, minutes = 0;
    if (is >> std::quoted(id) >> std::quoted(title) >> std::quoted(director) >> year >> minutes &&
        fieldError(id, title, director, year, minutes).empty()) {
        f = Film{title, director, year, minutes, id}; // точка коміту
        return is;
    }
    is.setstate(std::ios::failbit); // відмова синтаксична чи семантична, фільм не змінено
    return is;
}

// ===== ЛР6 крок 5: власний describe фільму =====
// Ховає обидві версії describe з бази, поки немає using.
std::string Film::describe() const {
    return title() + " (" + std::to_string(year()) + "), реж. " + director_;
}

// ===== ЛР11: розбір текстового запису =====
#include <sstream>

namespace {
// Ціле число без зайвого тексту: після числа можуть бути лише пробіли.
bool parseInt(const std::string& text, int& value) {
    std::istringstream ss(text);
    return ss >> value && (ss >> std::ws).eof();
}
} // namespace

bool parseRecord(const std::string& line, Film& out, std::string& reason) {
    std::istringstream ss(line);
    std::string id, title, director, yearText, minutesText;
    if (!std::getline(ss, id, ';') || !std::getline(ss, title, ';') ||
        !std::getline(ss, director, ';') || !std::getline(ss, yearText, ';') ||
        !std::getline(ss, minutesText)) {
        reason = "бракує полів";
        return false;
    }
    int year = 0, minutes = 0;
    if (!parseInt(yearText, year)) {
        reason = "рік не є цілим числом: " + yearText;
        return false;
    }
    if (!parseInt(minutesText, minutes)) {
        reason = "тривалість не є цілим числом: " + minutesText;
        return false;
    }
    reason = fieldError(id, title, director, year, minutes);
    if (!reason.empty()) {
        return false;
    }
    out = Film{title, director, year, minutes, id}; // точка коміту
    return true;
}
