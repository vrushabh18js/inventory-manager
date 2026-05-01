# Hybrid Inventory Manager

A console-based CRUD inventory manager that demonstrates mixed-language design:
**C** owns the data layer (binary file I/O); **C++** owns the UI layer (menus, STL, classes).

---

## Project structure

```
inventory_project/
├── include/
│   ├── inventory.h          # C struct + extern "C" API declarations
│   └── InventoryManager.h   # C++ class declaration
├── src/
│   ├── inventory.c          # C backend – binary file storage
│   ├── InventoryManager.cpp # C++ class – calls C API, uses STL
│   └── main.cpp             # Menu loop + input validation
├── Makefile                 # Primary build system
├── CMakeLists.txt           # Alternative CMake build
└── README.md
```

---

## Build & run

### Using Make (recommended)

```bash
cd inventory_project
make          # compiles C as C11, C++ as C++17, links into ./inventory
./inventory
```

To rebuild from scratch:

```bash
make clean && make
```

### Using CMake

```bash
cd inventory_project
cmake -B build
cmake --build build
./build/inventory
```

---

## How it works

| Layer | Language | Responsibility |
|-------|----------|----------------|
| `inventory.c` | C11 | `fread`/`fwrite`/`fseek` on `inventory.dat` |
| `InventoryManager.cpp` | C++17 | Wraps C API; uses `std::vector` + `std::sort` |
| `main.cpp` | C++17 | Menu loop, validated input, user messages |

**Persistence:** all records are stored as fixed-size `Item` structs in `inventory.dat` (binary). The file survives process restarts.

**Soft delete:** `delete_item` sets `is_deleted = 1` in-place via `fseek`; deleted records are never shown in list/view but remain in the file for potential recovery.

**STL usage:**
- `std::vector<Item>` — temporary buffer for `list_items` results
- `std::sort` — sorts by ID or name before printing

---

## Menu

```
╔══════════════════════════════╗
║     INVENTORY  MANAGER       ║
╠══════════════════════════════╣
║  1  Add item                 ║
║  2  View item by ID          ║
║  3  Update item              ║
║  4  Delete item              ║
║  5  List all items           ║
║  6  Exit                     ║
╚══════════════════════════════╝
```

---

## Input validation rules

| Field    | Rule |
|----------|------|
| ID       | Must be a positive integer (> 0) |
| Name     | Must not be empty |
| Quantity | Must be ≥ 0 |
| Price    | Must be ≥ 0.00 |

Invalid input shows an error message and re-prompts — the program never crashes.

---

## Test cases

- **TC-1 – Add & persist:** Added items with IDs 10, 20, 30 (Keyboard $49.99, Mouse $29.99, Monitor $199.00). Exited. Re-ran the program. Chose "List all" → all three items appeared correctly.

- **TC-2 – Duplicate ID rejected:** Tried to add another item with ID 10. Received "Failed – ID 10 may already exist." The original item was unchanged.

- **TC-3 – Update persists across restart:** Updated item 20 (Mouse) to quantity 5 and price $24.99. Exited. Re-ran. "View item 20" showed the updated values.

- **TC-4 – Delete hides item:** Deleted item 30 (Monitor). "View item 30" returned "not found." "List all" showed only IDs 10 and 20. After another restart, item 30 still did not appear.

- **TC-5 – Invalid input recovery:** On the "Add item" prompt, entered `-5` for ID → error shown, re-prompted. Entered `abc` for quantity → error shown, re-prompted. Entered an empty name → error shown, re-prompted. Program remained stable throughout.

---

## Acceptance checklist

- [x] Add 3 items, exit, run again → List all still shows them
- [x] Update an item → changes persist after restart
- [x] Deleted items do not appear in List or View
- [x] Duplicate IDs are rejected with an error message
- [x] C files compiled as C (`-std=c11`); C++ files as C++ (`-std=c++17`)
- [x] Linked into one executable via Make or CMake
