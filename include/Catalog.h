#pragma once

#include <string>
#include <vector>
#include <memory>
#include <ostream>
#include "MediaItem.h"

namespace bookstore {

class Catalog {
public:
    Catalog() = default;
    ~Catalog() = default;

    Catalog(const Catalog&) = delete;
    Catalog& operator=(const Catalog&) = delete;
    Catalog(Catalog&&) noexcept = default;
    Catalog& operator=(Catalog&&) noexcept = default;

    void addItem(std::unique_ptr<MediaItem> item);
    std::size_t size() const noexcept;

    const MediaItem& operator[](std::size_t index) const;
    Catalog& operator+=(std::unique_ptr<MediaItem> item);

    std::vector<const MediaItem*> search(const std::string& query) const;
    std::size_t applyGlobalSeasonalDiscount(double percent);
    double calculateTotalInventoryValue() const noexcept;

private:
    std::vector<std::unique_ptr<MediaItem>> items_;
};

std::ostream& operator<<(std::ostream& os, const Catalog& catalog);

} // namespace bookstore
