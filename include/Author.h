#pragma once

#include <string>
#include <stdexcept>

namespace bookstore {

class Author {
public:
    Author(int id, std::string fullName, std::string country);

    int getId() const noexcept;
    const std::string& getFullName() const noexcept;
    const std::string& getCountry() const noexcept;

private:
    int id_;
    std::string fullName_;
    std::string country_;
};

} // namespace bookstore
