#pragma once

#include <vector>
#include <algorithm>
#include <stdexcept>
#include <functional>

namespace bookstore {

template <typename T>
class Repository {
public:
    void add(T item) {
        items_.push_back(std::move(item));
    }

    std::size_t size() const noexcept {
        return items_.size();
    }

    bool empty() const noexcept {
        return items_.empty();
    }

    const std::vector<T>& getAll() const noexcept {
        return items_;
    }

    template <typename Predicate>
    const T* findFirst(Predicate pred) const {
        auto it = std::find_if(items_.begin(), items_.end(), pred);
        return (it != items_.end()) ? &(*it) : nullptr;
    }

    template <typename Predicate>
    std::vector<T> filter(Predicate pred) const {
        std::vector<T> result;
        std::copy_if(items_.begin(), items_.end(), std::back_inserter(result), pred);
        return result;
    }

    template <typename Predicate>
    std::size_t removeIf(Predicate pred) {
        auto oldSize = items_.size();
        items_.erase(std::remove_if(items_.begin(), items_.end(), pred), items_.end());
        return oldSize - items_.size();
    }

private:
    std::vector<T> items_;
};

template <typename Container, typename PriceExtractor>
double computeTotalValue(const Container& items, PriceExtractor extractor) {
    double sum = 0.0;
    for (const auto& item : items) {
        sum += extractor(item);
    }
    return sum;
}

} // namespace bookstore
