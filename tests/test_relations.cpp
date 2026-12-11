#include <gtest/gtest.h>
#include <memory>
#include "Author.h"
#include "Book.h"
#include "Customer.h"
#include "Order.h"

using namespace bookstore;

TEST(RelationsTest, AuthorAggregationSharedBetweenBooks) {
    auto author = std::make_shared<Author>(1, "Robert Martin", "USA");
    Book b1("111", "Clean Code", author, 900.0, 5);
    Book b2("222", "Clean Architecture", author, 950.0, 3);

    EXPECT_EQ(author.use_count(), 3);
    EXPECT_EQ(b1.getAuthorName(), "Robert Martin");
    EXPECT_EQ(b2.getAuthorName(), "Robert Martin");
}

TEST(RelationsTest, OrderCompositionAndCustomerAssociation) {
    auto author = std::make_shared<Author>(2, "Scott Meyers", "USA");
    Book book("333", "Effective Modern C++", author, 1000.0, 4);
    Customer customer(10, "Ivan Petrenko", "ivan@mail.com", 15.0);

    Order order(1001, customer);
    order.addItem(book, 2);
    EXPECT_EQ(book.getStock(), 2);
    EXPECT_DOUBLE_EQ(order.calculateTotal(), 1700.0);

    order.confirm();
    EXPECT_TRUE(order.isConfirmed());
    EXPECT_THROW(order.addItem(book, 1), std::logic_error);
}

TEST(RelationsTest, EmptyOrderConfirmationThrows) {
    Customer customer(11, "Olena Koval", "olena@mail.com", 0.0);
    Order order(1002, customer);
    EXPECT_THROW(order.confirm(), std::logic_error);
}
