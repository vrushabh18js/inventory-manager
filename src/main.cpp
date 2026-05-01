#include "InventoryManager.h"
#include <iostream>
#include <limits>
#include <string>

static int read_positive_int(const std::string &prompt)
{
    int v;
    while (true) {
        std::cout << prompt;
        if (std::cin >> v && v > 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return v;
        }
        std::cout << "Invalid input. Please enter a positive number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

static int read_non_negative_int(const std::string &prompt)
{
    int v;
    while (true) {
        std::cout << prompt;
        if (std::cin >> v && v >= 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return v;
        }
        std::cout << "Invalid input. Please enter 0 or more.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

static float read_non_negative_float(const std::string &prompt)
{
    float v;
    while (true) {
        std::cout << prompt;
        if (std::cin >> v && v >= 0.0f) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return v;
        }
        std::cout << "Invalid input. Price cannot be negative.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

static std::string read_name(const std::string &prompt)
{
    std::string s;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, s);
        if (!s.empty()) return s;
        std::cout << "Name cannot be empty. Try again.\n";
    }
}

static void show_menu()
{
    std::cout << "\n";
    std::cout << "---- Inventory Manager ----\n";
    std::cout << "1. Add item\n";
    std::cout << "2. View item by ID\n";
    std::cout << "3. Update item\n";
    std::cout << "4. Delete item\n";
    std::cout << "5. List all items\n";
    std::cout << "6. Exit\n";
    std::cout << "---------------------------\n";
    std::cout << "Enter choice: ";
}

int main()
{
    InventoryManager mgr;
    int choice = 0;

    std::cout << "Welcome to Inventory Manager\n";

    while (true) {
        show_menu();

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter a number between 1 and 6.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            std::cout << "\n-- Add New Item --\n";
            int id          = read_positive_int("Enter ID       : ");
            std::string nm  = read_name        ("Enter name     : ");
            int qty         = read_non_negative_int("Enter quantity : ");
            float pr        = read_non_negative_float("Enter price    : ");

            if (mgr.addItem(id, nm, qty, pr))
                std::cout << "Item added successfully.\n";
            else
                std::cout << "Error: ID " << id << " already exists.\n";
        }

        else if (choice == 2) {
            std::cout << "\n-- View Item --\n";
            int id = read_positive_int("Enter ID: ");
            if (!mgr.viewItem(id))
                std::cout << "Item with ID " << id << " not found.\n";
        }

        else if (choice == 3) {
            std::cout << "\n-- Update Item --\n";
            int id          = read_positive_int("Enter ID to update : ");
            std::string nm  = read_name        ("New name           : ");
            int qty         = read_non_negative_int("New quantity       : ");
            float pr        = read_non_negative_float("New price          : ");

            if (mgr.updateItem(id, nm, qty, pr))
                std::cout << "Item updated successfully.\n";
            else
                std::cout << "Item with ID " << id << " not found.\n";
        }

        else if (choice == 4) {
            std::cout << "\n-- Delete Item --\n";
            int id = read_positive_int("Enter ID to delete: ");
            if (mgr.deleteItem(id))
                std::cout << "Item deleted.\n";
            else
                std::cout << "Item with ID " << id << " not found.\n";
        }

        else if (choice == 5) {
            std::cout << "\n-- All Items --\n";
            std::cout << "Sort by: 1 = ID,  2 = Name: ";
            int s = 1;
            if (std::cin >> s) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            } else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                s = 1;
            }
            SortMode mode = (s == 2) ? SortMode::ByName : SortMode::ById;
            mgr.listItems(mode);
        }

        else if (choice == 6) {
            std::cout << "Goodbye.\n";
            break;
        }

        else {
            std::cout << "Please enter a number between 1 and 6.\n";
        }
    }

    return 0;
}
