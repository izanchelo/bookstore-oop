#include <gtest/gtest.h>
#include <memory>
#include <vector>
#include "Author.h"
#include "Customer.h"
#include "PrintedBook.h"
#include "EBook.h"
#include "Repository.h"

using namespace bookstore;

TEST(TemplatesTest, GenericRepositoryWithCustomers) {
    Repository<Customer> repo;
    EXPECT_TRUE(repo.empty());

    repo.add(Customer(1, "Ivan", "ivan@mail.com", 5.0));
    repo.add(Customer(2, "Maria", "maria@mail.com", 20.0));
    repo.add(Customer(3, "Petro", "petro@mail.com", 15.0));
    EXPECT_EQ(repo.size(), 3u);

    auto vip = repo.filter([](const Customer& c) { return c.getDiscountPercent() >= 15.0; });
    EXPECT_EQ(vip.size(), 2u);

    const Customer* c2 = repo.findFirst([](const Customer& c) { return c.getId() == 2; });
    ASSERT_NE(c2, nullptr);
    EXPECT_EQ(c2->getName(), "Maria");

    EXPECT_EQ(repo.findFirst([](const Customer& c) { return c.getId() == 99; }), nullptr);

    std::size_t removed = repo.removeIf([](const Customer& c) { return c.getDiscountPercent() < 10.0; });
    EXPECT_EQ(removed, 1u);
    EXPECT_EQ(repo.size(), 2u);
}

TEST(TemplatesTest, GenericComputeTotalValueAlgorithm) {
    auto author = std::make_shared<Author>(1, "Bjarne Stroustrup", "Denmark");
    std::vector<std::unique_ptr<MediaItem>> items;
    items.push_back(std::make_unique<PrintedBook>("111", "Book A", author, 1000.0, 300, true, 2));
    items.push_back(std::make_unique<EBook>("222", "Book B", author, 1000.0, 10.0, "PDF"));

    double total = computeTotalValue(items, [](const std::unique_ptr<MediaItem>& ptr) {
        return ptr->calculateFinalPrice();
    });
    EXPECT_DOUBLE_EQ(total, 1920.0);
}
