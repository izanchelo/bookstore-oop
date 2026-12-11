#pragma once

#include <string>
#include <memory>
#include <stdexcept>
#include "Author.h"

namespace bookstore {

class MediaItem {
public:
    MediaItem(std::string isbn, std::string title, std::shared_ptr<const Author> author, double basePrice);
    virtual ~MediaItem() = default;

    const std::string& getIsbn() const noexcept;
    const std::string& getTitle() const noexcept;
    std::shared_ptr<const Author> getAuthor() const noexcept;
    std::string getAuthorName() const;
    double getBasePrice() const noexcept;

    virtual double calculateFinalPrice() const noexcept = 0;
    virtual std::string getFormatInfo() const = 0;

protected:
    double basePrice_;

private:
    std::string isbn_;
    std::string title_;
    std::shared_ptr<const Author> author_;
};

} // namespace bookstore
