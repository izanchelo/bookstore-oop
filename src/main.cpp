#include <iostream>
#include "version.h"

int main() {
    std::cout << bookstore::kProjectName << " v" << bookstore::kVersion << '\n';
    std::cout << "Variant 8: Bookstore. Environment setup complete.\n";
    return 0;
}