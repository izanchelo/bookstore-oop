#pragma once

#include <string>

namespace bookstore {

class ISearchable {
public:
    virtual ~ISearchable() = default;
    virtual bool matchesQuery(const std::string& query) const = 0;
};

} // namespace bookstore
