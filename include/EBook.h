#pragma once

#include <string>
#include "MediaItem.h"

namespace bookstore {

class EBook : public MediaItem {
public:
    EBook(std::string isbn, std::string title, std::shared_ptr<const Author> author,
          double basePrice, double fileSizeMb, std::string fileFormat);

    double getFileSizeMb() const noexcept;
    const std::string& getFileFormat() const noexcept;

    double calculateFinalPrice() const noexcept override;
    std::string getFormatInfo() const override;

private:
    double fileSizeMb_;
    std::string fileFormat_;
};

} // namespace bookstore
