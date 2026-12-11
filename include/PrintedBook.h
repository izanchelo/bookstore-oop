#pragma once

#include <string>
#include "MediaItem.h"
#include "IDiscountable.h"

namespace bookstore {

class PrintedBook : public MediaItem, public IDiscountable {
public:
    PrintedBook(std::string isbn, std::string title, std::shared_ptr<const Author> author,
                double basePrice, int pages, bool hardcover, int stock);

    int getPages() const noexcept;
    bool isHardcover() const noexcept;
    int getStock() const noexcept;

    void restock(int amount);
    void sell(int amount);

    void applySeasonalDiscount(double percent) override;
    double getCurrentDiscount() const noexcept override;

    double calculateFinalPrice() const noexcept override;
    std::string getFormatInfo() const override;

private:
    int pages_;
    bool hardcover_;
    int stock_;
    double discountPercent_;
};

} // namespace bookstore
