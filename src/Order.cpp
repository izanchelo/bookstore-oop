#include "Order.h"
#include <utility>
#include <numeric>

namespace bookstore {

OrderItem::OrderItem(std::string isbn, std::string title, double unitPrice, int quantity)
    : isbn_(std::move(isbn)), title_(std::move(title)), unitPrice_(unitPrice), quantity_(quantity) {
    if (isbn_.empty() || title_.empty()) {
        throw std::invalid_argument("OrderItem requires valid ISBN and title");
    }
    if (unitPrice_ < 0.0 || quantity_ <= 0) {
        throw std::invalid_argument("Invalid price or quantity in OrderItem");
    }
}

const std::string& OrderItem::getIsbn() const noexcept { return isbn_; }
const std::string& OrderItem::getTitle() const noexcept { return title_; }
double OrderItem::getUnitPrice() const noexcept { return unitPrice_; }
int OrderItem::getQuantity() const noexcept { return quantity_; }
double OrderItem::getSubtotal() const noexcept { return unitPrice_ * quantity_; }

Order::Order(int orderId, const Customer& customer)
    : orderId_(orderId), customer_(customer), confirmed_(false) {
    if (orderId_ <= 0) {
        throw std::invalid_argument("Order ID must be positive");
    }
}

int Order::getOrderId() const noexcept { return orderId_; }
int Order::getCustomerId() const noexcept { return customer_.getId(); }
const std::string& Order::getCustomerName() const noexcept { return customer_.getName(); }
const std::vector<OrderItem>& Order::getItems() const noexcept { return items_; }
bool Order::isConfirmed() const noexcept { return confirmed_; }

void Order::addItem(Book& book, int quantity) {
    if (confirmed_) {
        throw std::logic_error("Cannot modify a confirmed order");
    }
    book.sell(quantity);
    items_.emplace_back(book.getIsbn(), book.getTitle(), book.getPrice(), quantity);
}

double Order::calculateTotal() const noexcept {
    double rawSum = 0.0;
    for (const auto& item : items_) {
        rawSum += item.getSubtotal();
    }
    double discountFactor = 1.0 - (customer_.getDiscountPercent() / 100.0);
    return rawSum * discountFactor;
}

void Order::confirm() {
    if (items_.empty()) {
        throw std::logic_error("Cannot confirm an empty order");
    }
    confirmed_ = true;
}

} // namespace bookstore
