#pragma once

#include <string>
#include <memory>
#include <stdexcept>
#include "Author.h"

namespace bookstore {

class Book {
public:
    Book();
    Book(std::string isbn, std::string title, std::shared_ptr<const Author> author, double price, int stock);

    const std::string& getIsbn() const noexcept;
    const std::string& getTitle() const noexcept;
    std::shared_ptr<const Author> getAuthor() const noexcept;
    std::string getAuthorName() const;
    double getPrice() const noexcept;
    int getStock() const noexcept;
    bool isAvailable() const noexcept;

    void setPrice(double newPrice);
    void restock(int amount);
    void sell(int amount);

private:
    std::string isbn_;
    std::string title_;
    std::shared_ptr<const Author> author_;
    double price_;
    int stock_;

    static void validate(const std::string& isbn, const std::string& title,
                         const std::shared_ptr<const Author>& author, double price, int stock);
};

} // namespace bookstore
