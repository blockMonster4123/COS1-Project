#pragma once

class Inventory;

enum ResourceType {
    RESOURCE_LEATHER,
    RESOURCE_RAW_BEEF,
    RESOURCE_STEAK,
    RESOURCE_WOOD,
    RESOURCE_WOOD_PLANKS,
    RESOURCE_STICKS,
    RESOURCE_COBBLESTONE,
    RESOURCE_COAL,
    RESOURCE_IRON,
    RESOURCE_DIAMOND,
    RESOURCE_COUNT
};

struct GatherResult {
    ResourceType type;
    int amount;
    bool dropOccurred;
    bool inventoryFull;
};

class Resources {
public:
    Resources();

    GatherResult gather(Inventory& inventory) const;
    double getDropRate(ResourceType type, bool hasIronPickaxe = false) const;

private:
    struct ResourceInfo {
        int minDroppedItems;
        int maxDroppedItems;
        double dropRate;
    };

    ResourceInfo resources[RESOURCE_COUNT];
};