#include <iostream>
#include <memory>
#include "version.h"
#include "Author.h"
#include "Book.h"
#include "Customer.h"
#include "Order.h"

int main() {
    auto author = std::make_shared<bookstore::Author>(1, "Bjarne Stroustrup", "Denmark");
    bookstore::Book book1("978-0-321-56384-2", "The C++ Programming Language", author, 1450.0, 5);
    bookstore::Book book2("978-0-13-499783-4", "A Tour of C++", author, 850.0, 8);

    bookstore::Customer customer(101, "Oleksandr Hryhoriev", "alex@example.com", 10.0);
    bookstore::Order order(5001, customer);
    order.addItem(book1, 1);
    order.addItem(book2, 2);
    order.confirm();

    std::cout << "Order #" << order.getOrderId() << " for " << order.getCustomerName() << '\n';
    std::cout << "Items count: " << order.getItems().size()
              << " | Total with 10% discount: " << order.calculateTotal() << " UAH\n";
    return 0;
}
