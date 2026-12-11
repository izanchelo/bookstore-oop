#include "Author.h"
#include <utility>

namespace bookstore {

Author::Author(int id, std::string fullName, std::string country)
    : id_(id), fullName_(std::move(fullName)), country_(std::move(country)) {
    if (id_ <= 0) {
        throw std::invalid_argument("Author ID must be positive");
    }
    if (fullName_.empty()) {
        throw std::invalid_argument("Author full name cannot be empty");
    }
    if (country_.empty()) {
        throw std::invalid_argument("Author country cannot be empty");
    }
}

int Author::getId() const noexcept { return id_; }
const std::string& Author::getFullName() const noexcept { return fullName_; }
const std::string& Author::getCountry() const noexcept { return country_; }

} // namespace bookstore
