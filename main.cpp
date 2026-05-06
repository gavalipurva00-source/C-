#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cstring>

#include "InventoryManager.hpp"

/* ===== Input helpers ===== */

static void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int readPositiveInt(const std::string &prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val > 0) {
            clearInput();
            return val;
        }
        std::cout << "  [!] Must be a positive integer. Try again.\n";
        clearInput();
    }
}

static int readNonNegInt(const std::string &prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= 0) {
            clearInput();
            return val;
        }
        std::cout << "  [!] Must be 0 or more. Try again.\n";
        clearInput();
    }
}

static float readNonNegFloat(const std::string &prompt) {
    float val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= 0.0f) {
            clearInput();
            return val;
        }
        std::cout << "  [!] Must be 0 or more. Try again.\n";
        clearInput();
    }
}

static std::string readNonEmptyString(const std::string &prompt) {
    std::string s;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, s);
        if (!s.empty()) return s;
        std::cout << "  [!] Name must not be empty. Try again.\n";
    }
}

/* ===== Display helpers ===== */

static void printHeader() {
    std::cout << "\n+------+----------------------------------------+----------+----------+\n";
    std::cout   << "| ID   | Name                                   | Quantity |  Price   |\n";
    std::cout   << "+------+----------------------------------------+----------+----------+\n";
}

static void printItem(const Item &it) {
    std::cout << "| " << std::left << std::setw(4)  << it.id       << " | "
              << std::left << std::setw(38) << it.name    << " | "
              << std::right << std::setw(8) << it.quantity << " | "
              << std::right << std::setw(8) << std::fixed << std::setprecision(2) << it.price
              << " |\n";
}

static void printFooter() {
    std::cout << "+------+----------------------------------------+----------+----------+\n";
}

/* ===== Menu actions ===== */

static void doAdd(InventoryManager &mgr) {
    std::cout << "\n--- Add Item ---\n";
    Item it{};
    it.id       = readPositiveInt("  ID       : ");
    std::string nm = readNonEmptyString("  Name     : ");
    std::strncpy(it.name, nm.c_str(), MAX_NAME_LEN - 1);
    it.name[MAX_NAME_LEN - 1] = '\0';
    it.quantity = readNonNegInt("  Quantity : ");
    it.price    = readNonNegFloat("  Price    : ");
    it.is_deleted = 0;

    if (mgr.addItem(it))
        std::cout << "  [OK] Item #" << it.id << " added.\n";
    else
        std::cout << "  [ERR] Failed – duplicate ID or write error.\n";
}

static void doView(InventoryManager &mgr) {
    std::cout << "\n--- View Item ---\n";
    int id = readPositiveInt("  ID: ");
    Item it{};
    if (mgr.getItem(id, it)) {
        printHeader();
        printItem(it);
        printFooter();
    } else {
        std::cout << "  [ERR] Item #" << id << " not found (or deleted).\n";
    }
}

static void doUpdate(InventoryManager &mgr) {
    std::cout << "\n--- Update Item ---\n";
    int id = readPositiveInt("  ID to update: ");
    Item existing{};
    if (!mgr.getItem(id, existing)) {
        std::cout << "  [ERR] Item #" << id << " not found (or deleted).\n";
        return;
    }
    std::cout << "  Current name    : " << existing.name     << "\n"
              << "  Current quantity: " << existing.quantity  << "\n"
              << "  Current price   : " << existing.price     << "\n\n"
              << "  Enter new values (leave ID as-is):\n";

    Item updated{};
    updated.id = id;
    std::string nm = readNonEmptyString("  New name     : ");
    std::strncpy(updated.name, nm.c_str(), MAX_NAME_LEN - 1);
    updated.name[MAX_NAME_LEN - 1] = '\0';
    updated.quantity   = readNonNegInt("  New quantity : ");
    updated.price      = readNonNegFloat("  New price    : ");
    updated.is_deleted = 0;

    if (mgr.updateItem(id, updated))
        std::cout << "  [OK] Item #" << id << " updated.\n";
    else
        std::cout << "  [ERR] Update failed.\n";
}

static void doDelete(InventoryManager &mgr) {
    std::cout << "\n--- Delete Item ---\n";
    int id = readPositiveInt("  ID to delete: ");
    if (mgr.deleteItem(id))
        std::cout << "  [OK] Item #" << id << " soft-deleted.\n";
    else
        std::cout << "  [ERR] Item #" << id << " not found or already deleted.\n";
}

static void doList(InventoryManager &mgr) {
    std::cout << "\n--- List All Items ---\n";
    std::cout << "  Sort by: [1] ID  [2] Name  > ";
    int choice = 0;
    std::cin >> choice;
    clearInput();

    auto by = (choice == 2) ? InventoryManager::SortBy::NAME
                             : InventoryManager::SortBy::ID;
    auto items = mgr.listAll(by);
    if (items.empty()) {
        std::cout << "  (no active items)\n";
        return;
    }
    printHeader();
    for (const auto &it : items) printItem(it);
    printFooter();
    std::cout << "  " << items.size() << " item(s) found.\n";
}

/* ===== Main ===== */

int main() {
    InventoryManager mgr;

    std::cout << "╔══════════════════════════════════════╗\n"
              << "║   Hybrid Inventory Manager  v1.0     ║\n"
              << "╚══════════════════════════════════════╝\n";

    while (true) {
        std::cout << "\n  1) Add item\n"
                  << "  2) View item\n"
                  << "  3) Update item\n"
                  << "  4) Delete item\n"
                  << "  5) List all\n"
                  << "  6) Exit\n"
                  << "  > ";

        int choice = 0;
        if (!(std::cin >> choice)) { clearInput(); continue; }
        clearInput();

        switch (choice) {
            case 1: doAdd(mgr);    break;
            case 2: doView(mgr);   break;
            case 3: doUpdate(mgr); break;
            case 4: doDelete(mgr); break;
            case 5: doList(mgr);   break;
            case 6:
                std::cout << "  Goodbye!\n";
                return 0;
            default:
                std::cout << "  [!] Invalid option.\n";
        }
    }
}
