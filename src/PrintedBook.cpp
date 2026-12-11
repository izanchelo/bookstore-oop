#include "PrintedBook.h"
#include "BookstoreExceptions.h"
#include <utility>
#include <stdexcept>

namespace bookstore {

PrintedBook::PrintedBook(std::string isbn, std::string title, std::shared_ptr<const Author> author,
                         double basePrice, int pages, bool hardcover, int stock)
    : MediaItem(std::move(isbn), std::move(title), std::move(author), basePrice),
      pages_(pages),
      hardcover_(hardcover),
      stock_(stock),
      discountPercent_(0.0) {
    if (pages_ <= 0) {
        throw std::invalid_argument("Page count must be positive");
    }
    if (stock_ < 0) {
        throw std::invalid_argument("Stock cannot be negative");
    }
}

int PrintedBook::getPages() const noexcept { return pages_; }
bool PrintedBook::isHardcover() const noexcept { return hardcover_; }
int PrintedBook::getStock() const noexcept { return stock_; }

void PrintedBook::restock(int amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Restock amount must be positive");
    }
    stock_ += amount;
}

void PrintedBook::sell(int amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Sell amount must be positive");
    }
    if (amount > stock_) {
        throw OutOfStockException(getIsbn(), amount, stock_);
    }
    stock_ -= amount;
}

void PrintedBook::applySeasonalDiscount(double percent) {
    if (percent < 0.0 || percent > 40.0) {
        throw std::invalid_argument("Printed book seasonal discount must be 0..40%");
    }
    discountPercent_ = percent;
}

double PrintedBook::getCurrentDiscount() const noexcept { return discountPercent_; }

double PrintedBook::calculateFinalPrice() const noexcept {
    double raw = hardcover_ ? (basePrice_ + 120.0) : basePrice_;
    return raw * (1.0 - discountPercent_ / 100.0);
}

std::string PrintedBook::getFormatInfo() const {
    return "Printed (" + std::to_string(pages_) + " pages, " +
           (hardcover_ ? "hardcover)" : "paperback)");
}

} // namespace bookstore
