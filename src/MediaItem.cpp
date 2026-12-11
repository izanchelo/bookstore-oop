#include "MediaItem.h"
#include <utility>
#include <algorithm>
#include <cctype>

namespace bookstore {

MediaItem::MediaItem(std::string isbn, std::string title, std::shared_ptr<const Author> author, double basePrice)
    : basePrice_(basePrice),
      isbn_(std::move(isbn)),
      title_(std::move(title)),
      author_(std::move(author)) {
    if (isbn_.empty()) {
        throw std::invalid_argument("ISBN cannot be empty");
    }
    if (title_.empty()) {
        throw std::invalid_argument("Title cannot be empty");
    }
    if (!author_) {
        throw std::invalid_argument("Author cannot be null");
    }
    if (basePrice_ < 0.0) {
        throw std::invalid_argument("Base price cannot be negative");
    }
}

const std::string& MediaItem::getIsbn() const noexcept { return isbn_; }
const std::string& MediaItem::getTitle() const noexcept { return title_; }
std::shared_ptr<const Author> MediaItem::getAuthor() const noexcept { return author_; }
std::string MediaItem::getAuthorName() const { return author_->getFullName(); }
double MediaItem::getBasePrice() const noexcept { return basePrice_; }

bool MediaItem::matchesQuery(const std::string& query) const {
    if (query.empty()) return true;
    auto toLower = [](std::string s) {
        std::transform(s.begin(), s.end(), s.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return s;
    };
    std::string q = toLower(query);
    return toLower(title_).find(q) != std::string::npos ||
           toLower(isbn_).find(q) != std::string::npos ||
           toLower(author_->getFullName()).find(q) != std::string::npos;
}

bool MediaItem::operator==(const MediaItem& other) const noexcept {
    return isbn_ == other.isbn_;
}

bool MediaItem::operator!=(const MediaItem& other) const noexcept {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const MediaItem& item) {
    os << "[" << item.getIsbn() << "] \"" << item.getTitle() << "\" by "
       << item.getAuthorName() << " (" << item.getFormatInfo()
       << ") - " << item.calculateFinalPrice() << " UAH";
    return os;
}

} // namespace bookstore
