#pragma once

namespace bookstore {

class IDiscountable {
public:
    virtual ~IDiscountable() = default;
    virtual void applySeasonalDiscount(double percent) = 0;
    virtual double getCurrentDiscount() const noexcept = 0;
};

} // namespace bookstore
