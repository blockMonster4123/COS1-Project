#define _CRT_RAND_S
#include <stdlib.h>
#include "Resources.h"

static int randomBetween(int minimum, int maximum) {
    unsigned int randomValue = 0;

    if (rand_s(&randomValue) != 0) {
        abort();
    }

    return minimum + randomValue % (maximum - minimum + 1);
}

Resources::Resources() {
    resources[RESOURCE_LEATHER] = { 0, 2, 0.6667, 0, 64 };
    resources[RESOURCE_RAW_BEEF] = { 1, 3, 1.0, 0, 64 };
    resources[RESOURCE_STEAK] = { 0, 0, 0.0, 0, 64 };
    resources[RESOURCE_WOOD] = { 0, 32, 1.0, 0, 64 };
    resources[RESOURCE_WOOD_PLANKS] = { 0, 0, 0.0, 0, 64 };
    resources[RESOURCE_STICKS] = { 0, 0, 0.0, 0, 64 };
    resources[RESOURCE_COBBLESTONE] = { 0, 32, 1.0, 0, 64 };
    resources[RESOURCE_COAL] = { 0, 32, 1.0, 0, 64 };
    resources[RESOURCE_IRON] = { 0, 32, 0.85, 0, 64 };
    resources[RESOURCE_DIAMOND] = { 0, 32, 0.10, 0, 64 };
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

int Resources::getInventoryCount(ResourceType type) const {
    if (type < RESOURCE_LEATHER || type >= RESOURCE_COUNT) {
        return 0;
    }

    return resources[type].inventory;
}

int Resources::gather(ResourceType type, bool hasIronPickaxe) {
    if (type < RESOURCE_LEATHER || type >= RESOURCE_COUNT) {
        return 0;
    }

    ResourceInfo& resource = resources[type];

    if (randomBetween(0, 9999) >= getDropRate(type, hasIronPickaxe) * 10000.0) {
        return 0;
    }

    int droppedItems = randomBetween(
        resource.minDroppedItems,
        resource.maxDroppedItems
    );

    int spaceRemaining = resource.maximumInventorySpace - resource.inventory;
    int itemsAdded = droppedItems < spaceRemaining ? droppedItems : spaceRemaining;

    resource.inventory += itemsAdded;
    return itemsAdded;
}

bool Resources::craftWoodPlanks() {
    ResourceInfo& wood = resources[RESOURCE_WOOD];
    ResourceInfo& planks = resources[RESOURCE_WOOD_PLANKS];

    if (wood.inventory < 1 || planks.maximumInventorySpace - planks.inventory < 4) {
        return false;
    }

    --wood.inventory;
    planks.inventory += 4;
    return true;
}

bool Resources::craftSticks() {
    ResourceInfo& planks = resources[RESOURCE_WOOD_PLANKS];
    ResourceInfo& sticks = resources[RESOURCE_STICKS];

    if (planks.inventory < 2 || sticks.maximumInventorySpace - sticks.inventory < 4) {
        return false;
    }

    planks.inventory -= 2;
    sticks.inventory += 4;
    return true;
}

bool Resources::cookSteak(int rawBeefToCook) {
    if (rawBeefToCook < 1 || rawBeefToCook > 8) {
        return false;
    }

    ResourceInfo& coal = resources[RESOURCE_COAL];
    ResourceInfo& rawBeef = resources[RESOURCE_RAW_BEEF];
    ResourceInfo& steak = resources[RESOURCE_STEAK];

    if (coal.inventory < 1 || rawBeef.inventory < rawBeefToCook || steak.maximumInventorySpace - steak.inventory < rawBeefToCook) {
        return false;
    }

    --coal.inventory;
    rawBeef.inventory -= rawBeefToCook;
    steak.inventory += rawBeefToCook;
    return true;
}