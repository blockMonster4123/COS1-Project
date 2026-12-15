#define _CRT_RAND_S
#include <stdlib.h>
#include "Resources.h"
#include "Inventory.h"
#include <cstdlib>

static int randomBetween(int minimum, int maximum) {
    unsigned int randomValue = 0;

    if (rand_s(&randomValue) != 0) {
        std::abort();
    }

    return minimum + randomValue % (maximum - minimum + 1);
}

static InventoryItem toInventoryItem(ResourceType type) {
    switch (type) {
    case RESOURCE_LEATHER:     return ITEM_LEATHER;
    case RESOURCE_RAW_BEEF:    return ITEM_RAW_BEEF;
    case RESOURCE_STEAK:       return ITEM_STEAK;
    case RESOURCE_WOOD:        return ITEM_WOOD;
    case RESOURCE_WOOD_PLANKS: return ITEM_WOOD_PLANKS;
    case RESOURCE_STICKS:      return ITEM_STICKS;
    case RESOURCE_COBBLESTONE: return ITEM_COBBLESTONE;
    case RESOURCE_COAL:        return ITEM_COAL;
    case RESOURCE_IRON:        return ITEM_IRON;
    case RESOURCE_DIAMOND:     return ITEM_DIAMOND;
    default:                   return ITEM_LEATHER;
    }
}

static bool canGather(ResourceType type, bool hasAnyPickaxe, bool hasStoneOrBetterPickaxe, bool hasIronPickaxe) {
    switch (type) {
    case RESOURCE_LEATHER:
    case RESOURCE_RAW_BEEF:
    case RESOURCE_WOOD:
        return true;

    case RESOURCE_COBBLESTONE:
    case RESOURCE_COAL:
        return hasAnyPickaxe;

    case RESOURCE_IRON:
        return hasStoneOrBetterPickaxe;

    case RESOURCE_DIAMOND:
        return hasIronPickaxe;

    default:
        return false;
    }
}

Resources::Resources() {
    resources[RESOURCE_LEATHER] = { 0, 2, 0.6667 };
    resources[RESOURCE_RAW_BEEF] = { 1, 3, 1.0 };
    resources[RESOURCE_STEAK] = { 0, 0, 0.0 };
    resources[RESOURCE_WOOD] = { 0, 32, 1.0 };
    resources[RESOURCE_WOOD_PLANKS] = { 0, 0, 0.0 };
    resources[RESOURCE_STICKS] = { 0, 0, 0.0 };
    resources[RESOURCE_COBBLESTONE] = { 0, 32, 1.0 };
    resources[RESOURCE_COAL] = { 0, 32, 1.0 };
    resources[RESOURCE_IRON] = { 0, 32, 0.85 };
    resources[RESOURCE_DIAMOND] = { 0, 32, 0.10 };
}

double Resources::getDropRate(ResourceType type, bool hasIronPickaxe) const {
    if (type < RESOURCE_LEATHER || type >= RESOURCE_COUNT) {
        return 0.0;
    }

    if (type == RESOURCE_DIAMOND && hasIronPickaxe) {
        return 0.30;
    }

    return resources[type].dropRate;
}

GatherResult Resources::gather(Inventory& inventory) const {
    const bool hasWoodPickaxe = inventory.getItemCount(ITEM_WOOD_PICKAXE) > 0;
    const bool hasStonePickaxe = inventory.getItemCount(ITEM_STONE_PICKAXE) > 0;
    const bool hasIronPickaxe = inventory.getItemCount(ITEM_IRON_PICKAXE) > 0;

    const bool hasAnyPickaxe = hasWoodPickaxe || hasStonePickaxe || hasIronPickaxe;
    const bool hasStoneOrBetterPickaxe = hasStonePickaxe || hasIronPickaxe;

    const ResourceType possibleResources[] = {
        RESOURCE_LEATHER,
        RESOURCE_RAW_BEEF,
        RESOURCE_WOOD,
        RESOURCE_COBBLESTONE,
        RESOURCE_COAL,
        RESOURCE_IRON,
        RESOURCE_DIAMOND
    };

    ResourceType availableResources[7];
    int availableCount = 0;
    int eligibleCount = 0;

    for (int i = 0; i < 7; ++i) {
        const ResourceType type = possibleResources[i];

        if (!canGather(type, hasAnyPickaxe, hasStoneOrBetterPickaxe, hasIronPickaxe)) {
            continue;
        }

        ++eligibleCount;

        if (inventory.getRemainingSpace(toInventoryItem(type)) > 0) {
            availableResources[availableCount] = type;
            ++availableCount;
        }
    }

    if (availableCount == 0) {
        return { RESOURCE_COUNT, 0, false, eligibleCount > 0 };
    }

    const ResourceType type = availableResources[randomBetween(0, availableCount - 1)];

    if (randomBetween(0, 9999) >= getDropRate(type, hasIronPickaxe) * 10000.0) {
        return { type, 0, false, false };
    }

    const int droppedItems = randomBetween(resources[type].minDroppedItems, resources[type].maxDroppedItems);

    if (droppedItems == 0) {
        return { type, 0, true, false };
    }

    const InventoryItem item = toInventoryItem(type);
    const int remainingSpace = inventory.getRemainingSpace(item);
    const int itemsToAdd = droppedItems < remainingSpace ? droppedItems : remainingSpace;

    if (!inventory.addItem(item, itemsToAdd)) {
        return { type, 0, false, true };
    }

    return { type, itemsToAdd, true, false };
}