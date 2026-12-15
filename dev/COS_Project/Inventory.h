#pragma once

enum InventoryItem {
    ITEM_LEATHER,
    ITEM_RAW_BEEF,
    ITEM_STEAK,
    ITEM_WOOD,
    ITEM_WOOD_PLANKS,
    ITEM_STICKS,
    ITEM_COBBLESTONE,
    ITEM_COAL,
    ITEM_IRON,
    ITEM_DIAMOND,

    ITEM_WOOD_SWORD,
    ITEM_WOOD_AXE,
    ITEM_WOOD_PICKAXE,
    ITEM_STONE_SWORD,
    ITEM_STONE_AXE,
    ITEM_STONE_PICKAXE,
    ITEM_IRON_SWORD,
    ITEM_IRON_AXE,
    ITEM_IRON_PICKAXE,
    ITEM_DIAMOND_SWORD,
    ITEM_DIAMOND_AXE,
    ITEM_DIAMOND_PICKAXE,

    INVENTORY_ITEM_COUNT
};

class Inventory {
public:
    Inventory() : itemCounts{} {}

    int getItemCount(InventoryItem item) const {
        if (!isValidItem(item)) {
            return 0;
        }

        return itemCounts[item];
    }

    int getRemainingSpace(InventoryItem item) const {
        if (!isValidItem(item)) {
            return 0;
        }

        return maximumStackSize - itemCounts[item];
    }

    bool canAddItem(InventoryItem item, int amount = 1) const {
        if (!isValidItem(item) || amount <= 0) {
            return false;
        }

        return itemCounts[item] + amount <= maximumStackSize;
    }

    bool addItem(InventoryItem item, int amount = 1) {
        if (!canAddItem(item, amount)) {
            return false;
        }

        itemCounts[item] += amount;
        return true;
    }

    bool removeItem(InventoryItem item, int amount = 1) {
        if (!isValidItem(item) || amount <= 0 ||
            itemCounts[item] < amount) {
            return false;
        }

        itemCounts[item] -= amount;
        return true;
    }

private:
    static const int maximumStackSize = 64;
    int itemCounts[INVENTORY_ITEM_COUNT];

    bool isValidItem(InventoryItem item) const {
        return item >= ITEM_LEATHER && item < INVENTORY_ITEM_COUNT;
    }
};