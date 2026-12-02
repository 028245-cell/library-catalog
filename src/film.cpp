#include "film.h"

namespace {
// Межі, що використовуються в інваріанті та в перевірках.
constexpr int kMinYear = 1888;
constexpr int kMaxYear = 2026;
constexpr int kMinDuration = 1;
constexpr int kMaxDuration = 600;
constexpr std::size_t kMaxNameLength = 100;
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

bool Film::isValidName(const std::string& name) {
    if (name.empty() || name.size() > kMaxNameLength) {
        return false;
    }
    // Назва не може складатися лише з пробілів.
    return name.find_first_not_of(' ') != std::string::npos;
}

bool Film::checkInvariant() const {
    return isValidName(title_) &&                          // пункт 1
           (director_.empty() || isValidName(director_)) && // пункт 2
           year_ >= kMinYear && year_ <= kMaxYear &&        // пункт 3
           durationMin_ >= kMinDuration &&                  // пункт 4
           durationMin_ <= kMaxDuration &&
           totalLicenses_ >= 0 &&                           // пункт 5
           availableLicenses_ >= 0 &&                       // пункт 6
           availableLicenses_ <= totalLicenses_;
}

bool Film::setTitle(const std::string& title) {
    if (!isValidName(title)) {
        return false;
    }
    title_ = title;
    return true;
}

bool Film::setDirector(const std::string& director) {
    if (!isValidName(director)) {
        return false;
    }
    director_ = director;
    return true;
}

bool Film::setYear(int year) {
    if (year < kMinYear || year > kMaxYear) {
        return false;
    }
    year_ = year;
    return true;
}

bool Film::setDuration(int minutes) {
    if (minutes < kMinDuration || minutes > kMaxDuration) {
        return false;
    }
    durationMin_ = minutes;
    return true;
}

bool Film::addLicenses(int n) {
    if (n <= 0) {
        return false;
    }
    totalLicenses_ += n;
    availableLicenses_ += n;
    return true;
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
