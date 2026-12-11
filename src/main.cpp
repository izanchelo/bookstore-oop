#include <iostream>
#include <memory>
#include <vector>
#include "Author.h"
#include "MediaItem.h"
#include "PrintedBook.h"
#include "EBook.h"

int main() {
    auto author = std::make_shared<bookstore::Author>(1, "Bjarne Stroustrup", "Denmark");

    std::vector<std::unique_ptr<bookstore::MediaItem>> catalog;
    catalog.push_back(std::make_unique<bookstore::PrintedBook>(
        "978-0-321-56384-2", "The C++ Programming Language", author, 1450.0, 1368, true, 5));
    catalog.push_back(std::make_unique<bookstore::EBook>(
        "978-0-13-499783-4", "A Tour of C++", author, 850.0, 14.5, "EPUB"));

    for (const auto& item : catalog) {
        std::cout << item->getTitle() << " -> " << item->getFormatInfo()
                  << " | Final price: " << item->calculateFinalPrice() << " UAH\n";
    }
    return 0;
}
