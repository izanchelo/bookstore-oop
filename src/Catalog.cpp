#include "Catalog.h"
#include "IDiscountable.h"
#include <stdexcept>

namespace bookstore {

void Catalog::addItem(std::unique_ptr<MediaItem> item) {
    if (!item) {
        throw std::invalid_argument("Cannot add null item to catalog");
    }
    items_.push_back(std::move(item));
}

std::size_t Catalog::size() const noexcept { return items_.size(); }

std::vector<const MediaItem*> Catalog::search(const std::string& query) const {
    std::vector<const MediaItem*> result;
    for (const auto& item : items_) {
        if (item->matchesQuery(query)) {
            result.push_back(item.get());
        }
    }
    return result;
}

std::size_t Catalog::applyGlobalSeasonalDiscount(double percent) {
    std::size_t updatedCount = 0;
    for (auto& item : items_) {
        if (auto* discountable = dynamic_cast<IDiscountable*>(item.get())) {
            discountable->applySeasonalDiscount(percent);
            ++updatedCount;
        }
    }
    return updatedCount;
}

double Catalog::calculateTotalInventoryValue() const noexcept {
    double total = 0.0;
    for (const auto& item : items_) {
        total += item->calculateFinalPrice();
    }
    return total;
}

} // namespace bookstore
