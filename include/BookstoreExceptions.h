#pragma once

#include <stdexcept>
#include <string>

namespace bookstore {

class BookstoreException : public std::runtime_error {
public:
    explicit BookstoreException(const std::string& message)
        : std::runtime_error(message) {}
};

class OutOfStockException : public BookstoreException {
public:
    OutOfStockException(const std::string& isbn, int requested, int available)
        : BookstoreException("Insufficient stock for ISBN " + isbn +
                             ": requested " + std::to_string(requested) +
                             ", available " + std::to_string(available)),
          isbn_(isbn),
          requested_(requested),
          available_(available) {}

    const std::string& getIsbn() const noexcept { return isbn_; }
    int getRequested() const noexcept { return requested_; }
    int getAvailable() const noexcept { return available_; }

private:
    std::string isbn_;
    int requested_;
    int available_;
};

class StorageException : public BookstoreException {
public:
    explicit StorageException(const std::string& path)
        : BookstoreException("Failed to open or write storage file: " + path) {}
};

} // namespace bookstore
