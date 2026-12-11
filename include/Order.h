#pragma once

#include <string>
#include <vector>
#include <stdexcept>
#include "Book.h"
#include "Customer.h"

namespace bookstore {

class OrderItem {
public:
    OrderItem(std::string isbn, std::string title, double unitPrice, int quantity);

    const std::string& getIsbn() const noexcept;
    const std::string& getTitle() const noexcept;
    double getUnitPrice() const noexcept;
    int getQuantity() const noexcept;
    double getSubtotal() const noexcept;

private:
    std::string isbn_;
    std::string title_;
    double unitPrice_;
    int quantity_;
};

class Order {
public:
    Order(int orderId, const Customer& customer);

    int getOrderId() const noexcept;
    int getCustomerId() const noexcept;
    const std::string& getCustomerName() const noexcept;
    const std::vector<OrderItem>& getItems() const noexcept;
    bool isConfirmed() const noexcept;

    void addItem(Book& book, int quantity);
    double calculateTotal() const noexcept;
    void confirm();

private:
    int orderId_;
    const Customer& customer_;
    std::vector<OrderItem> items_;
    bool confirmed_;
};

} // namespace bookstore
