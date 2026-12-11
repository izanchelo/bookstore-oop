#pragma once

#include <string>
#include <vector>
#include <memory>
#include "MediaItem.h"

namespace bookstore {

class Catalog {
public:
    void addItem(std::unique_ptr<MediaItem> item);
    std::size_t size() const noexcept;

    std::vector<const MediaItem*> search(const std::string& query) const;
    std::size_t applyGlobalSeasonalDiscount(double percent);
    double calculateTotalInventoryValue() const noexcept;

private:
    std::vector<std::unique_ptr<MediaItem>> items_;
};

} // namespace bookstore
