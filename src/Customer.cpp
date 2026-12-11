#include "Customer.h"
#include <utility>

namespace bookstore {

Customer::Customer(int id, std::string name, std::string email, double discountPercent)
    : id_(id), name_(std::move(name)), email_(std::move(email)), discountPercent_(discountPercent) {
    if (id_ <= 0) {
        throw std::invalid_argument("Customer ID must be positive");
    }
    if (name_.empty()) {
        throw std::invalid_argument("Customer name cannot be empty");
    }
    if (email_.find('@') == std::string::npos) {
        throw std::invalid_argument("Invalid customer email");
    }
    setDiscountPercent(discountPercent_);
}

int Customer::getId() const noexcept { return id_; }
const std::string& Customer::getName() const noexcept { return name_; }
const std::string& Customer::getEmail() const noexcept { return email_; }
double Customer::getDiscountPercent() const noexcept { return discountPercent_; }

void Customer::setDiscountPercent(double discount) {
    if (discount < 0.0 || discount > 50.0) {
        throw std::invalid_argument("Discount must be between 0 and 50 percent");
    }
    discountPercent_ = discount;
}

} // namespace bookstore
