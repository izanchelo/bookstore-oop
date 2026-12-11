#include <gtest/gtest.h>
#include <memory>
#include <vector>
#include "Author.h"
#include "MediaItem.h"
#include "PrintedBook.h"
#include "EBook.h"

using namespace bookstore;

TEST(InheritanceTest, PolymorphicPricesAndDescriptions) {
    auto author = std::make_shared<Author>(1, "Scott Meyers", "USA");

    std::vector<std::unique_ptr<MediaItem>> items;
    items.push_back(std::make_unique<PrintedBook>("111", "Effective C++", author, 1000.0, 320, true, 4));
    items.push_back(std::make_unique<PrintedBook>("222", "More Effective C++", author, 900.0, 336, false, 6));
    items.push_back(std::make_unique<EBook>("333", "Effective Modern C++", author, 1000.0, 12.0, "PDF"));

    EXPECT_DOUBLE_EQ(items[0]->calculateFinalPrice(), 1120.0);
    EXPECT_DOUBLE_EQ(items[1]->calculateFinalPrice(), 900.0);
    EXPECT_DOUBLE_EQ(items[2]->calculateFinalPrice(), 800.0);
    EXPECT_NE(items[0]->getFormatInfo().find("hardcover"), std::string::npos);
    EXPECT_NE(items[2]->getFormatInfo().find("PDF"), std::string::npos);
}

TEST(InheritanceTest, PrintedBookStockAndValidation) {
    auto author = std::make_shared<Author>(2, "Robert Martin", "USA");
    PrintedBook pb("444", "Clean Code", author, 950.0, 464, false, 2);

    pb.sell(2);
    EXPECT_EQ(pb.getStock(), 0);
    EXPECT_THROW(pb.sell(1), std::runtime_error);
    EXPECT_THROW(PrintedBook("555", "Bad", author, 500.0, 0, true, 1), std::invalid_argument);
}
