#pragma once

#include <string>
#include <utility>

#include "LibraryItem.h"

// Видача одиниці фонду глядачеві. Композиція, а не успадкування:
// видача НЕ є одиницею фонду, вона МАЄ у складі одиницю фонду.
class Loan {
public:
    Loan(int viewerCard, const LibraryItem& item, std::string issued, std::string due)
        : viewerCard_{viewerCard}, item_{&item},
          issued_{std::move(issued)}, due_{std::move(due)} {}

    int viewerCard() const { return viewerCard_; }
    const LibraryItem& item() const { return *item_; }
    const std::string& issued() const { return issued_; }
    const std::string& due() const { return due_; }

private:
    int viewerCard_;          // ідентифікатор читача (номер абонемента Viewer)
    const LibraryItem* item_; // вказівник на одиницю фонду (без володіння)
    std::string issued_;      // дата видачі
    std::string due_;         // дата повернення
};
