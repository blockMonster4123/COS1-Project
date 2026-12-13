#pragma once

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

class Resources {
public:
    Resources();

    int gather(ResourceType type, bool hasIronPickaxe = false);

    int getInventoryCount(ResourceType type) const;
    double getDropRate(ResourceType type, bool hasIronPickaxe = false) const;

    bool craftWoodPlanks();
    bool craftSticks();
    bool cookSteak(int rawBeefToCook);

private:
    struct ResourceInfo {
        int minDroppedItems;
        int maxDroppedItems;
        double dropRate;
        int inventory;
        int maximumInventorySpace;
    };

    ResourceInfo resources[RESOURCE_COUNT];
};