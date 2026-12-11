#include <iostream>
#include <memory>
#include "Author.h"
#include "Customer.h"
#include "PrintedBook.h"
#include "EBook.h"
#include "Repository.h"

int main() {
    bookstore::Repository<bookstore::Customer> customerRepo;
    customerRepo.add(bookstore::Customer(1, "Oleksandr Hryhoriev", "alex@example.com", 15.0));
    customerRepo.add(bookstore::Customer(2, "Olena Koval", "olena@example.com", 5.0));
    customerRepo.add(bookstore::Customer(3, "Taras Bondar", "taras@example.com", 20.0));

    auto vipCustomers = customerRepo.filter([](const bookstore::Customer& c) {
        return c.getDiscountPercent() >= 10.0;
    });

    std::cout << "Total customers: " << customerRepo.size()
              << " | VIP (>=10% discount): " << vipCustomers.size() << '\n';

    auto found = customerRepo.findFirst([](const bookstore::Customer& c) {
        return c.getId() == 2;
    });
    if (found) {
        std::cout << "Found customer #2: " << found->getName() << '\n';
    }
    return 0;
}
