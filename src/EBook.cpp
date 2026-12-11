#include "EBook.h"
#include <utility>
#include <stdexcept>

namespace bookstore {

EBook::EBook(std::string isbn, std::string title, std::shared_ptr<const Author> author,
             double basePrice, double fileSizeMb, std::string fileFormat)
    : MediaItem(std::move(isbn), std::move(title), std::move(author), basePrice),
      fileSizeMb_(fileSizeMb),
      fileFormat_(std::move(fileFormat)) {
    if (fileSizeMb_ <= 0.0) {
        throw std::invalid_argument("File size must be positive");
    }
    if (fileFormat_.empty()) {
        throw std::invalid_argument("File format cannot be empty");
    }
}

double EBook::getFileSizeMb() const noexcept { return fileSizeMb_; }
const std::string& EBook::getFileFormat() const noexcept { return fileFormat_; }

double EBook::calculateFinalPrice() const noexcept {
    return basePrice_ * 0.80;
}

std::string EBook::getFormatInfo() const {
    return "E-Book (" + fileFormat_ + ", " + std::to_string(static_cast<int>(fileSizeMb_)) + " MB)";
}

} // namespace bookstore
