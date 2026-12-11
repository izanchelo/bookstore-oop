#include <iostream>
#include <memory>
#include "Author.h"
#include "PrintedBook.h"
#include "EBook.h"
#include "Catalog.h"
#include "InventoryExporter.h"
#include "BookstoreExceptions.h"

int main() {
    auto author = std::make_shared<bookstore::Author>(1, "Bjarne Stroustrup", "Denmark");

    bookstore::Catalog catalog;
    auto book = std::make_unique<bookstore::PrintedBook>(
        "978-0-321-56384-2", "The C++ Programming Language", author, 1450.0, 1368, true, 2);

    try {
        book->sell(5);
    } catch (const bookstore::OutOfStockException& ex) {
        std::cout << "Caught domain exception: " << ex.what() << '\n';
    }

    catalog += std::move(book);
    catalog += std::make_unique<bookstore::EBook>(
        "978-0-13-499783-4", "A Tour of C++", author, 850.0, 14.5, "EPUB");

    bookstore::InventoryExporter::exportReport(catalog, "inventory_report.txt");
    std::cout << "Inventory report successfully exported to inventory_report.txt\n";
    return 0;
}
