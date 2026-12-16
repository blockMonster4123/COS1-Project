#pragma once
#include "Inventory.h"

class Weapons {
public:
    int woodSword = 4;
    int stoneSword = 5;
    int ironSword = 6;
    int diamondSword = 7;

    int woodAxe = 7;
    int stoneAxe = 9;
    int ironAxe = 9;
    int diamondAxe = 9;

    int woodPickaxe = 2;
    int stonePickaxe = 3;
    int ironPickaxe = 4;
    int diamondPickaxe = 5;

    bool craftWoodSword(Inventory& inventory) const {
        return craftWeapon(inventory, ITEM_WOOD_PLANKS, ITEM_WOOD_SWORD, 2, 1);
    }

    bool craftWoodAxe(Inventory& inventory) const {
        return craftWeapon(inventory, ITEM_WOOD_PLANKS, ITEM_WOOD_AXE, 3, 2);
    }

    bool craftWoodPickaxe(Inventory& inventory) const {
        return craftWeapon(inventory, ITEM_WOOD_PLANKS, ITEM_WOOD_PICKAXE, 3, 2);
    }

    bool craftStoneSword(Inventory& inventory) const {
        return craftWeapon(inventory, ITEM_COBBLESTONE, ITEM_STONE_SWORD, 2, 1);
    }

    bool craftStoneAxe(Inventory& inventory) const {
        return craftWeapon(inventory, ITEM_COBBLESTONE, ITEM_STONE_AXE, 3, 2);
    }

    bool craftStonePickaxe(Inventory& inventory) const {
        return craftWeapon(inventory, ITEM_COBBLESTONE, ITEM_STONE_PICKAXE, 3, 2);
    }

    bool craftIronSword(Inventory& inventory) const {
        return craftWeapon(inventory, ITEM_IRON, ITEM_IRON_SWORD, 2, 1);
    }

    bool craftIronAxe(Inventory& inventory) const {
        return craftWeapon(inventory, ITEM_IRON, ITEM_IRON_AXE, 3, 2);
    }

    bool craftIronPickaxe(Inventory& inventory) const {
        return craftWeapon(inventory, ITEM_IRON, ITEM_IRON_PICKAXE, 3, 2);
    }

    bool craftDiamondSword(Inventory& inventory) const {
        return craftWeapon(inventory, ITEM_DIAMOND, ITEM_DIAMOND_SWORD, 2, 1);
    }

    bool craftDiamondAxe(Inventory& inventory) const {
        return craftWeapon(inventory, ITEM_DIAMOND, ITEM_DIAMOND_AXE, 3, 2);
    }

    bool craftDiamondPickaxe(Inventory& inventory) const {
        return craftWeapon(inventory, ITEM_DIAMOND, ITEM_DIAMOND_PICKAXE, 3, 2);
    }

private:
    bool craftWeapon(Inventory& inventory, InventoryItem material, InventoryItem result, int materialRequired, int sticksRequired) const {
        if (inventory.getItemCount(material) < materialRequired || inventory.getItemCount(ITEM_STICKS) < sticksRequired || !inventory.canAddItem(result)) {
            return false;
        }

        inventory.removeItem(material, materialRequired);
        inventory.removeItem(ITEM_STICKS, sticksRequired);
        inventory.addItem(result);
        return true;
    }
};