#pragma once

#include <string>
#include <stdexcept>

namespace bookstore {

class Customer {
public:
    Customer(int id, std::string name, std::string email, double discountPercent = 0.0);

    int getId() const noexcept;
    const std::string& getName() const noexcept;
    const std::string& getEmail() const noexcept;
    double getDiscountPercent() const noexcept;

    void setDiscountPercent(double discount);

private:
    int id_;
    std::string name_;
    std::string email_;
    double discountPercent_;
};

} // namespace bookstore
