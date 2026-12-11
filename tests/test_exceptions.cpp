#include <gtest/gtest.h>
#include <memory>
#include <fstream>
#include <sstream>
#include <cstdio>
#include "Author.h"
#include "PrintedBook.h"
#include "EBook.h"
#include "Catalog.h"
#include "InventoryExporter.h"
#include "BookstoreExceptions.h"

using namespace bookstore;

TEST(ExceptionsTest, OutOfStockExceptionPreservesStateAndDetails) {
    auto author = std::make_shared<Author>(1, "Scott Meyers", "USA");
    PrintedBook book("978-0321334879", "Effective C++", author, 1000.0, 320, true, 3);

    try {
        book.sell(5);
        FAIL() << "Expected OutOfStockException";
    } catch (const OutOfStockException& ex) {
        EXPECT_EQ(ex.getIsbn(), "978-0321334879");
        EXPECT_EQ(ex.getRequested(), 5);
        EXPECT_EQ(ex.getAvailable(), 3);
        EXPECT_EQ(book.getStock(), 3); // Strong exception guarantee
    }
}

TEST(ExceptionsTest, InventoryExporterWritesFileAndThrowsOnInvalidPath) {
    auto author = std::make_shared<Author>(2, "Robert Martin", "USA");
    Catalog catalog;
    catalog += std::make_unique<PrintedBook>("111", "Clean Code", author, 950.0, 464, false, 2);

    const std::string testFile = "test_inventory_output.txt";
    ASSERT_NO_THROW(InventoryExporter::exportReport(catalog, testFile));

    std::ifstream in(testFile);
    ASSERT_TRUE(in.is_open());
    std::ostringstream buffer;
    buffer << in.rdbuf();
    in.close();
    std::remove(testFile.c_str());

    EXPECT_NE(buffer.str().find("Clean Code"), std::string::npos);
    EXPECT_NE(buffer.str().find("950 UAH"), std::string::npos);

    EXPECT_THROW(InventoryExporter::exportReport(catalog, ""), StorageException);
}
