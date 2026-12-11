#include "InventoryExporter.h"
#include "BookstoreExceptions.h"
#include <fstream>

namespace bookstore {

void InventoryExporter::exportReport(const Catalog& catalog, const std::string& filePath) {
    if (filePath.empty()) {
        throw StorageException("<empty path>");
    }

    std::ofstream out(filePath, std::ios::out | std::ios::trunc);
    if (!out.is_open()) {
        throw StorageException(filePath);
    }

    out << catalog;
    out << "Total inventory value: " << catalog.calculateTotalInventoryValue() << " UAH\n";

    if (!out.good()) {
        throw StorageException(filePath);
    }
}

} // namespace bookstore
