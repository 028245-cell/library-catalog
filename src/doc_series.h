#pragma once

#include <string>

#include "LibraryItem.h"

// Документальний серіал (сезон) - різновид носія з кількістю епізодів.
class DocSeries final : public LibraryItem {
public:
    // База ініціалізується у списку ініціалізації, далі власне поле.
    DocSeries(std::string id, std::string title, int year, int episodes);

    int episodes() const noexcept { return episodes_; }
    void addEpisode() { ++episodes_; } // вийшов новий епізод

    // ЛР7: реалізація інтерфейсу LibraryItem
    std::string describe() const override;                             // опис сезону
    int viewingMinutes() const override { return episodes_ * 45; }     // епізод - 45 хв
    double dailyRent() const override { return 4.0 * episodes_; }      // 4 грн за епізод
    DocSeries* clone() const override { return new DocSeries(*this); } // коваріантний тип
    // ЛР12: двійкове збереження, порядок полів - docs/format.md
    void serialize(std::ostream& os) const override;
    void deserialize(std::istream& is) override;
    std::uint16_t typeTag() const override { return kDocSeriesTag; }

private:
    int episodes_; // кількість епізодів, >= 1
};

// ЛР11: потокові оператори сезону, формат: "код" "назва" рік епізоди
#include <iosfwd>
std::ostream& operator<<(std::ostream& os, const DocSeries& s);
std::istream& operator>>(std::istream& is, DocSeries& s);
