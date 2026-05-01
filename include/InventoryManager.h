#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include <string>

enum class SortMode { ById, ByName };

class InventoryManager {
public:
    /** Add a new item.  Returns false if id is duplicate or I/O fails. */
    bool addItem(int id, const std::string &name, int quantity, float price);

    /** Print the item with the given id.  Returns false if not found. */
    bool viewItem(int id);

    /** Overwrite the record.  Returns false if id not found. */
    bool updateItem(int id, const std::string &name, int quantity, float price);

    /** Soft-delete.  Returns false if id not found. */
    bool deleteItem(int id);

    /**
     * Print all active items sorted by id (default) or name.
     * Returns the number of items printed.
     */
    int listItems(SortMode mode = SortMode::ById);
};

#endif /* INVENTORY_MANAGER_H */
