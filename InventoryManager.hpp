#ifndef INVENTORY_MANAGER_HPP
#define INVENTORY_MANAGER_HPP

#include "inventory.h"
#include <vector>
#include <algorithm>
#include <string>

class InventoryManager {
public:
    /* ---------- CRUD wrappers ---------- */

    bool addItem(const Item &item) {
        return add_item(&item) == 1;
    }

    bool getItem(int id, Item &out) {
        return get_item(id, &out) == 1;
    }

    bool updateItem(int id, const Item &updated) {
        return update_item(id, &updated) == 1;
    }

    bool deleteItem(int id) {
        return delete_item(id) == 1;
    }

    /* ---------- listing / sorting ---------- */

    enum class SortBy { ID, NAME };

    std::vector<Item> listAll(SortBy by = SortBy::ID) {
        const int MAX = 10000;
        std::vector<Item> buf(MAX);
        int n = list_items(buf.data(), MAX);
        buf.resize(n);

        if (by == SortBy::NAME) {
            std::sort(buf.begin(), buf.end(), [](const Item &a, const Item &b){
                return std::string(a.name) < std::string(b.name);
            });
        } else {
            std::sort(buf.begin(), buf.end(), [](const Item &a, const Item &b){
                return a.id < b.id;
            });
        }
        return buf;
    }
};

#endif /* INVENTORY_MANAGER_HPP */
