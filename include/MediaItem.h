#pragma once

#include <string>
#include <memory>
#include <stdexcept>
#include <ostream>
#include "Author.h"
#include "ISearchable.h"

namespace bookstore {

class MediaItem : public ISearchable {
public:
    MediaItem(std::string isbn, std::string title, std::shared_ptr<const Author> author, double basePrice);
    virtual ~MediaItem() = default;

    const std::string& getIsbn() const noexcept;
    const std::string& getTitle() const noexcept;
    std::shared_ptr<const Author> getAuthor() const noexcept;
    std::string getAuthorName() const;
    double getBasePrice() const noexcept;

    bool matchesQuery(const std::string& query) const override;

    virtual double calculateFinalPrice() const noexcept = 0;
    virtual std::string getFormatInfo() const = 0;

    bool operator==(const MediaItem& other) const noexcept;
    bool operator!=(const MediaItem& other) const noexcept;

protected:
    double basePrice_;

private:
    std::string isbn_;
    std::string title_;
    std::shared_ptr<const Author> author_;
};

std::ostream& operator<<(std::ostream& os, const MediaItem& item);

} // namespace bookstore
