#include "Book.h"
#include <utility>

namespace bookstore {

void Book::validate(const std::string& isbn, const std::string& title,
                    const std::shared_ptr<const Author>& author, double price, int stock) {
    if (isbn.empty()) {
        throw std::invalid_argument("ISBN cannot be empty");
    }
    if (title.empty()) {
        throw std::invalid_argument("Book title cannot be empty");
    }
    if (!author) {
        throw std::invalid_argument("Author cannot be null");
    }
    if (price < 0.0) {
        throw std::invalid_argument("Price cannot be negative");
    }
    if (stock < 0) {
        throw std::invalid_argument("Stock quantity cannot be negative");
    }
}

Book::Book()
    : isbn_("000-0-00-000000-0"),
      title_("Untitled"),
      author_(std::make_shared<Author>(1, "Unknown Author", "Unknown")),
      price_(0.0),
      stock_(0) {}

Book::Book(std::string isbn, std::string title, std::shared_ptr<const Author> author, double price, int stock)
    : isbn_(std::move(isbn)),
      title_(std::move(title)),
      author_(std::move(author)),
      price_(price),
      stock_(stock) {
    validate(isbn_, title_, author_, price_, stock_);
}

const std::string& Book::getIsbn() const noexcept { return isbn_; }
const std::string& Book::getTitle() const noexcept { return title_; }
std::shared_ptr<const Author> Book::getAuthor() const noexcept { return author_; }
std::string Book::getAuthorName() const { return author_->getFullName(); }
double Book::getPrice() const noexcept { return price_; }
int Book::getStock() const noexcept { return stock_; }
bool Book::isAvailable() const noexcept { return stock_ > 0; }

void Book::setPrice(double newPrice) {
    if (newPrice < 0.0) {
        throw std::invalid_argument("Price cannot be negative");
    }
    price_ = newPrice;
}

void Book::restock(int amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Restock amount must be positive");
    }
    stock_ += amount;
}

void Book::sell(int amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Sell amount must be positive");
    }
    if (amount > stock_) {
        throw std::runtime_error("Not enough books in stock");
    }
    stock_ -= amount;
}

} // namespace bookstore
