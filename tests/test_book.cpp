#include <gtest/gtest.h>
#include "Book.h"

using bookstore::Book;

TEST(BookTest, DefaultConstructorCreatesValidBook) {
    Book b;
    EXPECT_EQ(b.getIsbn(), "000-0-00-000000-0");
    EXPECT_EQ(b.getPrice(), 0.0);
    EXPECT_EQ(b.getStock(), 0);
    EXPECT_FALSE(b.isAvailable());
}

TEST(BookTest, ParameterizedConstructorAndGetters) {
    Book b("978-0-13-235088-4", "Clean Code", "Robert Martin", 980.0, 10);
    EXPECT_EQ(b.getIsbn(), "978-0-13-235088-4");
    EXPECT_EQ(b.getTitle(), "Clean Code");
    EXPECT_EQ(b.getAuthor(), "Robert Martin");
    EXPECT_DOUBLE_EQ(b.getPrice(), 980.0);
    EXPECT_EQ(b.getStock(), 10);
    EXPECT_TRUE(b.isAvailable());
}

TEST(BookTest, InvalidConstructorArgumentsThrow) {
    EXPECT_THROW(Book("", "Title", "Author", 100.0, 1), std::invalid_argument);
    EXPECT_THROW(Book("123", "", "Author", 100.0, 1), std::invalid_argument);
    EXPECT_THROW(Book("123", "Title", "", 100.0, 1), std::invalid_argument);
    EXPECT_THROW(Book("123", "Title", "Author", -10.0, 1), std::invalid_argument);
    EXPECT_THROW(Book("123", "Title", "Author", 100.0, -5), std::invalid_argument);
}

TEST(BookTest, PriceAndStockOperations) {
    Book b("978-0-13-235088-4", "Clean Code", "Robert Martin", 980.0, 4);
    b.setPrice(1050.0);
    EXPECT_DOUBLE_EQ(b.getPrice(), 1050.0);
    EXPECT_THROW(b.setPrice(-1.0), std::invalid_argument);

    b.restock(6);
    EXPECT_EQ(b.getStock(), 10);

    b.sell(3);
    EXPECT_EQ(b.getStock(), 7);
    EXPECT_THROW(b.sell(8), std::runtime_error);
    EXPECT_THROW(b.sell(0), std::invalid_argument);
}
