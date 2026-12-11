#pragma once

#include <string>
#include "Catalog.h"

namespace bookstore {

class InventoryExporter {
public:
    static void exportReport(const Catalog& catalog, const std::string& filePath);
};

} // namespace bookstore
