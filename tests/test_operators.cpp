#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include <type_traits>
#include "Author.h"
#include "PrintedBook.h"
#include "EBook.h"
#include "Catalog.h"

using namespace bookstore;

TEST(OperatorsTest, EqualityStreamAndIndexingOperators) {
    auto author = std::make_shared<Author>(1, "Scott Meyers", "USA");
    PrintedBook pb1("978-0321334879", "Effective C++", author, 1000.0, 320, true, 4);
    EBook ebSameIsbn("978-0321334879", "Effective C++ Digital", author, 900.0, 10.0, "PDF");
    EBook ebOther("978-1491903995", "Effective Modern C++", author, 1000.0, 12.0, "EPUB");

    EXPECT_TRUE(pb1 == ebSameIsbn);
    EXPECT_TRUE(pb1 != ebOther);

    std::ostringstream oss;
    oss << pb1;
    EXPECT_NE(oss.str().find("Effective C++"), std::string::npos);
    EXPECT_NE(oss.str().find("1120"), std::string::npos);

    Catalog catalog;
    catalog += std::make_unique<PrintedBook>("111", "Book One", author, 500.0, 200, false, 2);
    EXPECT_EQ(catalog[0].getTitle(), "Book One");
    EXPECT_THROW((void)catalog[1], std::out_of_range);
}

TEST(OperatorsTest, RuleOfFiveMoveOnlyCatalogSemantics) {
    static_assert(!std::is_copy_constructible_v<Catalog>, "Catalog must not be copyable");
    static_assert(!std::is_copy_assignable_v<Catalog>, "Catalog must not be copy-assignable");
    static_assert(std::is_move_constructible_v<Catalog>, "Catalog must be movable");
    static_assert(std::is_move_assignable_v<Catalog>, "Catalog must be move-assignable");

    auto author = std::make_shared<Author>(2, "Robert Martin", "USA");
    Catalog c1;
    c1 += std::make_unique<PrintedBook>("222", "Clean Code", author, 950.0, 464, false, 3);

    Catalog c2 = std::move(c1);
    EXPECT_EQ(c2.size(), 1u);
    EXPECT_EQ(c1.size(), 0u);
}
