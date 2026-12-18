#pragma once
#include <array>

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

    ITEM_LEATHER_HELMET,
    ITEM_LEATHER_CHESTPLATE,
    ITEM_LEATHER_LEGGINGS,
    ITEM_LEATHER_BOOTS,
    ITEM_IRON_HELMET,
    ITEM_IRON_CHESTPLATE,
    ITEM_IRON_LEGGINGS,
    ITEM_IRON_BOOTS,
    ITEM_DIAMOND_HELMET,
    ITEM_DIAMOND_CHESTPLATE,
    ITEM_DIAMOND_LEGGINGS,
    ITEM_DIAMOND_BOOTS,

    INVENTORY_ITEM_COUNT
};

class Inventory {
public:
    using ItemCounts = std::array<int, INVENTORY_ITEM_COUNT>;
    using EquippedItems = std::array<bool, INVENTORY_ITEM_COUNT>;

    ItemCounts getItemCounts() const {
        ItemCounts counts{};

        for (int i = 0; i < INVENTORY_ITEM_COUNT; ++i) {
            counts[i] = itemCounts[i];
        }

        return counts;
    }

    EquippedItems getEquippedItems() const {
        EquippedItems equipped{};

        for (int i = 0; i < INVENTORY_ITEM_COUNT; ++i) {
            equipped[i] = equippedItems[i];
        }

        return equipped;
    }

    bool restoreState(const ItemCounts& counts, const EquippedItems& equipped) {
        bool occupiedSlots[8]{};

        for (int i = 0; i < INVENTORY_ITEM_COUNT; ++i) {
            const InventoryItem item = static_cast<InventoryItem>(i);
            const int maximum = isEquipment(item) ? 1 : maximumStackSize;

            if (counts[i] < 0 || counts[i] > maximum) {
                return false;
            }

            if (equipped[i]) {
                const int slot = equipmentSlot(item);

                if (slot == 0 || counts[i] == 0 || occupiedSlots[slot]) {
                    return false;
                }

                occupiedSlots[slot] = true;
            }
        }

        for (int i = 0; i < INVENTORY_ITEM_COUNT; ++i) {
            itemCounts[i] = counts[i];
            equippedItems[i] = equipped[i];
        }

        return true;
    }

    Inventory() : itemCounts{}, equippedItems{} {}

    void clear() {
        for (int i = 0; i < INVENTORY_ITEM_COUNT; ++i) {
            itemCounts[i] = 0;
            equippedItems[i] = false;
        }
    }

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

        const int limit = isEquipment(item) ? 1 : maximumStackSize;
        return limit - itemCounts[item];
    }

    bool canAddItem(InventoryItem item, int amount = 1) const {
        return isValidItem(item) && amount > 0 && itemCounts[item] + amount <= (isEquipment(item) ? 1 : maximumStackSize);
    }

    bool addItem(InventoryItem item, int amount = 1) {
        if (!canAddItem(item, amount)) {
            return false;
        }

        itemCounts[item] += amount;
        return true;
    }

    bool removeItem(InventoryItem item, int amount = 1) {
        if (!isValidItem(item) || amount <= 0 || itemCounts[item] < amount || isEquipped(item)) {
            return false;
        }

        itemCounts[item] -= amount;
        return true;
    }

    bool canCraft(InventoryItem material, int materialAmount, InventoryItem secondMaterial, int secondAmount, InventoryItem result, int resultAmount) const {
        if (materialAmount < 0 || secondAmount < 0 || resultAmount <= 0 || !canAddItem(result, resultAmount)) {
            return false;
        }

        if (getItemCount(material) < materialAmount) {
            return false;
        }

        return secondAmount == 0 || getItemCount(secondMaterial) >= secondAmount;
    }

    bool craft(InventoryItem material, int materialAmount, InventoryItem secondMaterial, int secondAmount, InventoryItem result, int resultAmount) {
        if (!canCraft(material, materialAmount, secondMaterial, secondAmount, result, resultAmount)) {
            return false;
        }

        if (materialAmount > 0) {
            itemCounts[material] -= materialAmount;
        }
        if (secondAmount > 0) {
            itemCounts[secondMaterial] -= secondAmount;
        }

        itemCounts[result] += resultAmount;

        if (isEquipment(result)) {
            autoEquipIfBetter(result);
        }

        return true;
    }

    bool isEquipped(InventoryItem item) const {
        return isValidItem(item) && equippedItems[item];
    }

    bool equip(InventoryItem item) {
        if (!isValidItem(item) || !isEquipment(item) || itemCounts[item] == 0) {
            return false;
        }

        const int slot = equipmentSlot(item);

        for (int i = 0; i < INVENTORY_ITEM_COUNT; ++i) {
            const InventoryItem other = static_cast<InventoryItem>(i);
            
            if (equippedItems[i] && equipmentSlot(other) == slot) {
                equippedItems[i] = false;
            }
        }

        equippedItems[item] = true;
        return true;
    }

    bool dropItem(InventoryItem item) {
        if (!isValidItem(item) || itemCounts[item] == 0 || isEquipped(item)) {
            return false;
        }

        --itemCounts[item];
        return true;
    }

    bool eatItem(InventoryItem item) {
        if ((item != ITEM_RAW_BEEF && item != ITEM_STEAK) || itemCounts[item] == 0) {
            return false;
        }

        --itemCounts[item];
        return true;
    }

private:
    static const int maximumStackSize = 64;
    int itemCounts[INVENTORY_ITEM_COUNT];
    bool equippedItems[INVENTORY_ITEM_COUNT];

    bool isValidItem(InventoryItem item) const {
        return item >= ITEM_LEATHER && item < INVENTORY_ITEM_COUNT;
    }

    bool isEquipment(InventoryItem item) const {
        return equipmentSlot(item) != 0;
    }

    int equipmentSlot(InventoryItem item) const {
        switch (item) {
        case ITEM_WOOD_SWORD:
        case ITEM_STONE_SWORD:
        case ITEM_IRON_SWORD:
        case ITEM_DIAMOND_SWORD:
            return 1;
        case ITEM_WOOD_AXE:
        case ITEM_STONE_AXE:
        case ITEM_IRON_AXE:
        case ITEM_DIAMOND_AXE:
            return 2;
        case ITEM_WOOD_PICKAXE:
        case ITEM_STONE_PICKAXE:
        case ITEM_IRON_PICKAXE:
        case ITEM_DIAMOND_PICKAXE:
            return 3;
        case ITEM_LEATHER_HELMET:
        case ITEM_IRON_HELMET:
        case ITEM_DIAMOND_HELMET:
            return 4;
        case ITEM_LEATHER_CHESTPLATE:
        case ITEM_IRON_CHESTPLATE:
        case ITEM_DIAMOND_CHESTPLATE:
            return 5;
        case ITEM_LEATHER_LEGGINGS:
        case ITEM_IRON_LEGGINGS:
        case ITEM_DIAMOND_LEGGINGS:
            return 6;
        case ITEM_LEATHER_BOOTS:
        case ITEM_IRON_BOOTS:
        case ITEM_DIAMOND_BOOTS:
            return 7;
        default:
            return 0;
        }
    }

    int equipmentRank(InventoryItem item) const {
        switch (item) {
        case ITEM_WOOD_SWORD:
        case ITEM_WOOD_AXE:
        case ITEM_WOOD_PICKAXE:
            return 1;
        case ITEM_STONE_SWORD:
        case ITEM_STONE_AXE:
        case ITEM_STONE_PICKAXE:
            return 2;
        case ITEM_IRON_SWORD:
        case ITEM_IRON_AXE:
        case ITEM_IRON_PICKAXE:
        case ITEM_IRON_HELMET:
        case ITEM_IRON_CHESTPLATE:
        case ITEM_IRON_LEGGINGS:
        case ITEM_IRON_BOOTS:
            return 3;
        case ITEM_DIAMOND_SWORD:
        case ITEM_DIAMOND_AXE:
        case ITEM_DIAMOND_PICKAXE:
        case ITEM_DIAMOND_HELMET:
        case ITEM_DIAMOND_CHESTPLATE:
        case ITEM_DIAMOND_LEGGINGS:
        case ITEM_DIAMOND_BOOTS:
            return 4;
        case ITEM_LEATHER_HELMET:
        case ITEM_LEATHER_CHESTPLATE:
        case ITEM_LEATHER_LEGGINGS:
        case ITEM_LEATHER_BOOTS:
            return 1;
        default:
            return 0;
        }
    }

    void autoEquipIfBetter(InventoryItem item) {
        const int slot = equipmentSlot(item);
        int currentRank = 0;

        for (int i = 0; i < INVENTORY_ITEM_COUNT; ++i) {
            const InventoryItem current = static_cast<InventoryItem>(i);
            if (equippedItems[i] && equipmentSlot(current) == slot) {
                currentRank = equipmentRank(current);
                break;
            }
        }

        if (equipmentRank(item) > currentRank) {
            equip(item);
        }
    }
};