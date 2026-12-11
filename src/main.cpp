#include <iostream>
#include "version.h"
#include "Book.h"

int main() {
    std::cout << bookstore::kProjectName << " v" << bookstore::kVersion << '\n';

    bookstore::Book book("978-0-321-56384-2", "The C++ Programming Language", "Bjarne Stroustrup", 1450.0, 5);
    std::cout << "Book: " << book.getTitle() << " by " << book.getAuthor()
              << " | Price: " << book.getPrice() << " UAH | Stock: " << book.getStock() << '\n';

    book.sell(2);
    std::cout << "After selling 2 copies, stock: " << book.getStock() << '\n';
    return 0;
}
