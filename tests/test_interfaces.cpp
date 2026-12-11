#include <gtest/gtest.h>
#include <memory>
#include "Author.h"
#include "PrintedBook.h"
#include "EBook.h"
#include "Catalog.h"

using namespace bookstore;

TEST(InterfacesTest, DynamicCastAppliesDiscountOnlyToDiscountable) {
    auto author = std::make_shared<Author>(1, "Scott Meyers", "USA");
    Catalog catalog;

    // PrintedBook реалізує IDiscountable (1000 + 120 = 1120 -> -10% = 1008)
    catalog.addItem(std::make_unique<PrintedBook>("111", "Effective C++", author, 1000.0, 320, true, 4));
    // EBook не реалізує IDiscountable (має фіксовану знижку 20% -> 800)
    catalog.addItem(std::make_unique<EBook>("222", "Effective Modern C++", author, 1000.0, 12.0, "PDF"));

    std::size_t count = catalog.applyGlobalSeasonalDiscount(10.0);
    EXPECT_EQ(count, 1u);
    EXPECT_DOUBLE_EQ(catalog.calculateTotalInventoryValue(), 1808.0);
}

TEST(InterfacesTest, CaseInsensitiveSearchWorksAcrossFields) {
    auto author = std::make_shared<Author>(2, "Robert Martin", "USA");
    Catalog catalog;

    catalog.addItem(std::make_unique<PrintedBook>("978-0132350884", "Clean Code", author, 950.0, 464, false, 2));
    catalog.addItem(std::make_unique<EBook>("978-0134494166", "Clean Architecture", author, 900.0, 9.5, "EPUB"));

    EXPECT_EQ(catalog.search("clean").size(), 2u);
    EXPECT_EQ(catalog.search("architecture").size(), 1u);
    EXPECT_EQ(catalog.search("martin").size(), 2u);
    EXPECT_EQ(catalog.search("unknown").size(), 0u);
}
