#pragma once

namespace bookstore {
    inline constexpr const char* kProjectName = "Bookstore Information System";
    inline constexpr const char* kVersion = "0.1.0";

    inline int getBuildCheck() noexcept {
        return 1;
    }
} // namespace bookstore