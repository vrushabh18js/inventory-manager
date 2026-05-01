/*  src/InventoryManager.cpp
 *  C++ layer: InventoryManager class, STL vector + sort, pretty-print helpers.
 */

#include "InventoryManager.h"
#include "inventory.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

/* ════════════════════════════════════════════════════════════════════════════
 *  Internal print helpers
 * ════════════════════════════════════════════════════════════════════════════ */

static void print_header()
{
    std::cout
        << "\n"
        << std::left
        << std::setw(6)  << "ID"
        << std::setw(42) << "Name"
        << std::setw(10) << "Qty"
        << std::setw(10) << "Price"
        << "\n"
        << std::string(68, '-')
        << "\n";
}

static void print_item(const Item &it)
{
    std::cout
        << std::left
        << std::setw(6)  << it.id
        << std::setw(42) << it.name
        << std::setw(10) << it.quantity
        << std::fixed << std::setprecision(2)
        << std::setw(10) << it.price
        << "\n";
}

/* ════════════════════════════════════════════════════════════════════════════
 *  InventoryManager implementation
 * ════════════════════════════════════════════════════════════════════════════ */

/* ── add ─────────────────────────────────────────────────────────────────── */
bool InventoryManager::addItem(int id,
                               const std::string &name,
                               int quantity,
                               float price)
{
    Item it{};
    it.id         = id;
    it.quantity   = quantity;
    it.price      = price;
    it.is_deleted = 0;

    /* safe copy into fixed-length char array */
    name.copy(it.name, sizeof(it.name) - 1);
    it.name[sizeof(it.name) - 1] = '\0';

    return add_item(&it) == 1;
}

/* ── view ────────────────────────────────────────────────────────────────── */
bool InventoryManager::viewItem(int id)
{
    Item it{};
    if (get_item(id, &it) != 1)
        return false;

    print_header();
    print_item(it);
    return true;
}

/* ── update ──────────────────────────────────────────────────────────────── */
bool InventoryManager::updateItem(int id,
                                  const std::string &name,
                                  int quantity,
                                  float price)
{
    Item it{};
    it.id         = id;
    it.quantity   = quantity;
    it.price      = price;
    it.is_deleted = 0;

    name.copy(it.name, sizeof(it.name) - 1);
    it.name[sizeof(it.name) - 1] = '\0';

    return update_item(id, &it) == 1;
}

/* ── delete ──────────────────────────────────────────────────────────────── */
bool InventoryManager::deleteItem(int id)
{
    return delete_item(id) == 1;
}

/* ── list (with STL vector + sort) ──────────────────────────────────────── */
int InventoryManager::listItems(SortMode mode)
{
    /* Use a generous upper bound; real apps would query the count first. */
    constexpr int MAX = 4096;
    std::vector<Item> buf(MAX);

    int count = list_items(buf.data(), MAX);
    if (count <= 0) {
        std::cout << "\n  (no active items)\n";
        return 0;
    }

    buf.resize(static_cast<std::size_t>(count));

    /* ── STL sort ── */
    if (mode == SortMode::ByName) {
        std::sort(buf.begin(), buf.end(),
                  [](const Item &a, const Item &b) {
                      return std::string(a.name) < std::string(b.name);
                  });
    } else {                              /* SortMode::ById  (default) */
        std::sort(buf.begin(), buf.end(),
                  [](const Item &a, const Item &b) {
                      return a.id < b.id;
                  });
    }

    print_header();
    for (const auto &it : buf)
        print_item(it);

    std::cout << "\n  Total: " << count << " item(s)\n";
    return count;
}
