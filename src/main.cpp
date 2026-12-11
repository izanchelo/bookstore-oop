#include <iostream>
#include <memory>
#include "Author.h"
#include "PrintedBook.h"
#include "EBook.h"
#include "Catalog.h"

int main() {
    auto author = std::make_shared<bookstore::Author>(1, "Bjarne Stroustrup", "Denmark");

    bookstore::Catalog catalog;
    catalog += std::make_unique<bookstore::PrintedBook>(
        "978-0-321-56384-2", "The C++ Programming Language", author, 1450.0, 1368, true, 5);
    catalog += std::make_unique<bookstore::EBook>(
        "978-0-13-499783-4", "A Tour of C++", author, 850.0, 14.5, "EPUB");

    bookstore::Catalog movedCatalog = std::move(catalog);
    std::cout << movedCatalog;
    return 0;
}
