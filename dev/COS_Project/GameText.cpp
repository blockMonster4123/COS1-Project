#include "GameText.h"
#include "Inventory.h"
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <iomanip>
#include <random>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

enum RecipeKind {
    RECIPE_STANDARD,
    RECIPE_COOK_STEAK
};

struct CraftRecipe {
    const char* name;
    InventoryItem material;
    int materialAmount;
    InventoryItem secondMaterial;
    int secondAmount;
    InventoryItem result;
    int resultAmount;
    RecipeKind kind;
};

struct CombatMob {
    MobType type;
    double health;
    MobArmor armor;
};

static const CraftRecipe recipes[] = {
    { "Wood planks", ITEM_WOOD, 1, ITEM_LEATHER, 0, ITEM_WOOD_PLANKS, 4, RECIPE_STANDARD },
    { "Sticks", ITEM_WOOD_PLANKS, 2, ITEM_LEATHER, 0, ITEM_STICKS, 4, RECIPE_STANDARD },

    { "Leather helmet", ITEM_LEATHER, 5, ITEM_LEATHER, 0, ITEM_LEATHER_HELMET, 1, RECIPE_STANDARD },
    { "Leather chestplate", ITEM_LEATHER, 8, ITEM_LEATHER, 0, ITEM_LEATHER_CHESTPLATE, 1, RECIPE_STANDARD },
    { "Leather leggings", ITEM_LEATHER, 7, ITEM_LEATHER, 0, ITEM_LEATHER_LEGGINGS, 1, RECIPE_STANDARD },
    { "Leather boots", ITEM_LEATHER, 4, ITEM_LEATHER, 0, ITEM_LEATHER_BOOTS, 1, RECIPE_STANDARD },

    { "Iron helmet", ITEM_IRON, 5, ITEM_LEATHER, 0, ITEM_IRON_HELMET, 1, RECIPE_STANDARD },
    { "Iron chestplate", ITEM_IRON, 8, ITEM_LEATHER, 0, ITEM_IRON_CHESTPLATE, 1, RECIPE_STANDARD },
    { "Iron leggings", ITEM_IRON, 7, ITEM_LEATHER, 0, ITEM_IRON_LEGGINGS, 1, RECIPE_STANDARD },
    { "Iron boots", ITEM_IRON, 4, ITEM_LEATHER, 0, ITEM_IRON_BOOTS, 1, RECIPE_STANDARD },

    { "Diamond helmet", ITEM_DIAMOND, 5, ITEM_LEATHER, 0, ITEM_DIAMOND_HELMET, 1, RECIPE_STANDARD },
    { "Diamond chestplate", ITEM_DIAMOND, 8, ITEM_LEATHER, 0, ITEM_DIAMOND_CHESTPLATE, 1, RECIPE_STANDARD },
    { "Diamond leggings", ITEM_DIAMOND, 7, ITEM_LEATHER, 0, ITEM_DIAMOND_LEGGINGS, 1, RECIPE_STANDARD },
    { "Diamond boots", ITEM_DIAMOND, 4, ITEM_LEATHER, 0, ITEM_DIAMOND_BOOTS, 1, RECIPE_STANDARD },

    { "Wood sword", ITEM_WOOD_PLANKS, 2, ITEM_STICKS, 1, ITEM_WOOD_SWORD, 1, RECIPE_STANDARD },
    { "Wood axe", ITEM_WOOD_PLANKS, 3, ITEM_STICKS, 2, ITEM_WOOD_AXE, 1, RECIPE_STANDARD },
    { "Wood pickaxe", ITEM_WOOD_PLANKS, 3, ITEM_STICKS, 2, ITEM_WOOD_PICKAXE, 1, RECIPE_STANDARD },

    { "Stone sword", ITEM_COBBLESTONE, 2, ITEM_STICKS, 1, ITEM_STONE_SWORD, 1, RECIPE_STANDARD },
    { "Stone axe", ITEM_COBBLESTONE, 3, ITEM_STICKS, 2, ITEM_STONE_AXE, 1, RECIPE_STANDARD },
    { "Stone pickaxe", ITEM_COBBLESTONE, 3, ITEM_STICKS, 2, ITEM_STONE_PICKAXE, 1, RECIPE_STANDARD },

    { "Iron sword", ITEM_IRON, 2, ITEM_STICKS, 1, ITEM_IRON_SWORD, 1, RECIPE_STANDARD },
    { "Iron axe", ITEM_IRON, 3, ITEM_STICKS, 2, ITEM_IRON_AXE, 1, RECIPE_STANDARD },
    { "Iron pickaxe", ITEM_IRON, 3, ITEM_STICKS, 2, ITEM_IRON_PICKAXE, 1, RECIPE_STANDARD },

    { "Diamond sword", ITEM_DIAMOND, 2, ITEM_STICKS, 1, ITEM_DIAMOND_SWORD, 1, RECIPE_STANDARD },
    { "Diamond axe", ITEM_DIAMOND, 3, ITEM_STICKS, 2, ITEM_DIAMOND_AXE, 1, RECIPE_STANDARD },
    { "Diamond pickaxe", ITEM_DIAMOND, 3, ITEM_STICKS, 2, ITEM_DIAMOND_PICKAXE, 1, RECIPE_STANDARD },

    { "Steak", ITEM_RAW_BEEF, 1, ITEM_COAL, 1, ITEM_STEAK, 1, RECIPE_COOK_STEAK }
};

static const InventoryItem inventoryItems[] = {
    ITEM_LEATHER, ITEM_RAW_BEEF, ITEM_STEAK, ITEM_WOOD, ITEM_WOOD_PLANKS, ITEM_STICKS, ITEM_COBBLESTONE, ITEM_COAL, ITEM_IRON, ITEM_DIAMOND, ITEM_WOOD_SWORD, ITEM_WOOD_AXE, ITEM_WOOD_PICKAXE,
    ITEM_STONE_SWORD, ITEM_STONE_AXE, ITEM_STONE_PICKAXE, ITEM_IRON_SWORD, ITEM_IRON_AXE, ITEM_IRON_PICKAXE, ITEM_DIAMOND_SWORD, ITEM_DIAMOND_AXE, ITEM_DIAMOND_PICKAXE, ITEM_LEATHER_HELMET,
    ITEM_LEATHER_CHESTPLATE, ITEM_LEATHER_LEGGINGS, ITEM_LEATHER_BOOTS, ITEM_IRON_HELMET, ITEM_IRON_CHESTPLATE, ITEM_IRON_LEGGINGS, ITEM_IRON_BOOTS, ITEM_DIAMOND_HELMET, ITEM_DIAMOND_CHESTPLATE,
    ITEM_DIAMOND_LEGGINGS, ITEM_DIAMOND_BOOTS
};

static int combatRandom(int minimum, int maximum) {
    static std::random_device device;
    static std::mt19937 generator(device());
    std::uniform_int_distribution<int> distribution(minimum, maximum);
    return distribution(generator);
}

static const char* mobName(MobType type) {
    switch (type) {
    case MobType::Zombie: return "Zombie";
    case MobType::ZombieLeader: return "Zombie leader";
    case MobType::Skeleton: return "Skeleton";
    case MobType::Spider: return "Spider";
    }
    return "Mob";
}

static HostileMobType toPlayerDamageMob(MobType type) {
    switch (type) {
    case MobType::Skeleton: return MOB_SKELETON;
    case MobType::Spider: return MOB_SPIDER;
    default: return MOB_ZOMBIE;
    }
}

static ArmorSet playerArmorSet(const Inventory& inventory) {
    if (inventory.isEquipped(ITEM_DIAMOND_HELMET) || inventory.isEquipped(ITEM_DIAMOND_CHESTPLATE) || inventory.isEquipped(ITEM_DIAMOND_LEGGINGS) || inventory.isEquipped(ITEM_DIAMOND_BOOTS)) {
        return ARMOR_DIAMOND;
    }

    if (inventory.isEquipped(ITEM_IRON_HELMET) || inventory.isEquipped(ITEM_IRON_CHESTPLATE) || inventory.isEquipped(ITEM_IRON_LEGGINGS) || inventory.isEquipped(ITEM_IRON_BOOTS)) {
        return ARMOR_IRON;
    }

    if (inventory.isEquipped(ITEM_LEATHER_HELMET) || inventory.isEquipped(ITEM_LEATHER_CHESTPLATE) || inventory.isEquipped(ITEM_LEATHER_LEGGINGS) || inventory.isEquipped(ITEM_LEATHER_BOOTS)) {
        return ARMOR_LEATHER;
    }

    return ARMOR_NONE;
}

static int playerArmorRating(const Inventory& inventory) {
    int rating = 0;

    if (inventory.isEquipped(ITEM_LEATHER_HELMET)) rating += 1;
    if (inventory.isEquipped(ITEM_LEATHER_CHESTPLATE)) rating += 3;
    if (inventory.isEquipped(ITEM_LEATHER_LEGGINGS)) rating += 2;
    if (inventory.isEquipped(ITEM_LEATHER_BOOTS)) rating += 1;

    if (inventory.isEquipped(ITEM_IRON_HELMET)) rating += 2;
    if (inventory.isEquipped(ITEM_IRON_CHESTPLATE)) rating += 6;
    if (inventory.isEquipped(ITEM_IRON_LEGGINGS)) rating += 5;
    if (inventory.isEquipped(ITEM_IRON_BOOTS)) rating += 2;

    if (inventory.isEquipped(ITEM_DIAMOND_HELMET)) rating += 3;
    if (inventory.isEquipped(ITEM_DIAMOND_CHESTPLATE)) rating += 8;
    if (inventory.isEquipped(ITEM_DIAMOND_LEGGINGS)) rating += 6;
    if (inventory.isEquipped(ITEM_DIAMOND_BOOTS)) rating += 3;

    return rating;
}

static int mobArmorRating(const MobArmor& armor) {
    int helmet = 0;
    int chestplate = 0;
    int leggings = 0;
    int boots = 0;

    switch (armor.material) {
    case ArmorMaterial::Leather:
        helmet = 1; chestplate = 3; leggings = 2; boots = 1;
        break;
    case ArmorMaterial::Iron:
        helmet = 2; chestplate = 6; leggings = 5; boots = 2;
        break;
    case ArmorMaterial::Diamond:
        helmet = 3; chestplate = 8; leggings = 6; boots = 3;
        break;
    case ArmorMaterial::None:
        return 0;
    }

    return (armor.helmet ? helmet : 0) +
        (armor.chestplate ? chestplate : 0) +
        (armor.leggings ? leggings : 0) +
        (armor.boots ? boots : 0);
}

static ArmorSet mobArmorSet(const MobArmor& armor) {
    switch (armor.material) {
    case ArmorMaterial::Leather: return ARMOR_LEATHER;
    case ArmorMaterial::Iron: return ARMOR_IRON;
    case ArmorMaterial::Diamond: return ARMOR_DIAMOND;
    default: return ARMOR_NONE;
    }
}

static const char* armorMaterialName(ArmorMaterial material) {
    switch (material) {
    case ArmorMaterial::Leather: return "Leather";
    case ArmorMaterial::Iron: return "Iron";
    case ArmorMaterial::Diamond: return "Diamond";
    default: return "No";
    }
}

static DifficultyLevel toDifficultyLevel(int difficulty) {
    if (difficulty == 1) return DIFFICULTY_EASY;
    if (difficulty == 3) return DIFFICULTY_HARD;
    return DIFFICULTY_NORMAL;
}

static bool isWhitespace(char character) {
    return character == ' ' || character == '\t' || character == '\n' || character == '\r';
}

static std::string normalizeInput(const std::string& input) {
    std::string choice;

    for (char character : input) {
        if (choice.empty() && isWhitespace(character)) {
            continue;
        }

        if (character >= 'A' && character <= 'Z') {
            character += 'a' - 'A';
        }

        choice += character;
    }

    while (!choice.empty() && isWhitespace(choice.back())) {
        choice.pop_back();
    }

    return choice;
}

static const char* resourceName(ResourceType type) {
    switch (type) {
    case RESOURCE_LEATHER:
        return "leather";
    case RESOURCE_RAW_BEEF:
        return "raw beef";
    case RESOURCE_WOOD:
        return "wood";
    case RESOURCE_COBBLESTONE:
        return "cobblestone";
    case RESOURCE_COAL:
        return "coal";
    case RESOURCE_IRON:
        return "iron";
    case RESOURCE_DIAMOND:
        return "diamond";
    default:
        return "supplies";
    }
}

static const char* itemName(InventoryItem item) {
    switch (item) {
    case ITEM_LEATHER:
        return "leather";
    case ITEM_RAW_BEEF:
        return "raw beef";
    case ITEM_STEAK:
        return "steak";
    case ITEM_WOOD:
        return "wood";
    case ITEM_WOOD_PLANKS:
        return "wood planks";
    case ITEM_STICKS:
        return "sticks";
    case ITEM_COBBLESTONE:
        return "cobblestone";
    case ITEM_COAL:
        return "coal";
    case ITEM_IRON:
        return "iron";
    case ITEM_DIAMOND:
        return "diamond";

    case ITEM_WOOD_SWORD:
        return "Wood sword";
    case ITEM_WOOD_AXE:
        return "Wood axe";
    case ITEM_WOOD_PICKAXE:
        return "Wood pickaxe";
    case ITEM_STONE_SWORD:
        return "Stone sword";
    case ITEM_STONE_AXE:
        return "Stone axe";
    case ITEM_STONE_PICKAXE:
        return "Stone pickaxe";
    case ITEM_IRON_SWORD:
        return "Iron sword";
    case ITEM_IRON_AXE:
        return "Iron axe";
    case ITEM_IRON_PICKAXE:
        return "Iron pickaxe";
    case ITEM_DIAMOND_SWORD:
        return "Diamond sword";
    case ITEM_DIAMOND_AXE:
        return "Diamond axe";
    case ITEM_DIAMOND_PICKAXE:
        return "Diamond pickaxe";

    case ITEM_LEATHER_HELMET:
        return "Leather helmet";
    case ITEM_LEATHER_CHESTPLATE:
        return "Leather chestplate";
    case ITEM_LEATHER_LEGGINGS:
        return "Leather leggings";
    case ITEM_LEATHER_BOOTS:
        return "Leather boots";
    case ITEM_IRON_HELMET:
        return "Iron helmet";
    case ITEM_IRON_CHESTPLATE:
        return "Iron chestplate";
    case ITEM_IRON_LEGGINGS:
        return "Iron leggings";
    case ITEM_IRON_BOOTS:
        return "Iron boots";
    case ITEM_DIAMOND_HELMET:
        return "Diamond helmet";
    case ITEM_DIAMOND_CHESTPLATE:
        return "Diamond chestplate";
    case ITEM_DIAMOND_LEGGINGS:
        return "Diamond leggings";
    case ITEM_DIAMOND_BOOTS:
        return "Diamond boots";

    default:
        return "Unknown item";
    }
}

static bool parseNumber(const std::string& text, int& number) {
    if (text.empty()) {
        return false;
    }

    number = 0;

    for (char character : text) {
        if (character < '0' || character > '9') {
            return false;
        }

        number = number * 10 + (character - '0');

        if (number > 10000) {
            return false;
        }
    }

    return true;
}

void GameText::gatherSupplies() {
    const GatherResult result = resources.gather(player.getInventory());

    if (result.inventoryFull) {
        std::cout << "Your inventory is full for all supplies you can gather.\n\n";
    } else if (!result.dropOccurred || result.amount == 0) {
        std::cout << "You searched, but didn't find any " << resourceName(result.type) << ".\n\n";
    } else {
        std::cout << "You gathered " << result.amount << ' ' << resourceName(result.type) << ".\n\n";
    }
}

void GameText::clearConsole() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void GameText::findMobs(int difficulty) {
    if (combatRandom(1, 100) > 70) {
        std::cout << "You searched, but found no mobs.\n\n";
        return;
    }

    const int mobCount = combatRandom(1, 100) <= 20 ? 2 : 1;
    fightMobs(difficulty, mobCount);
}

bool GameText::fightMobs(int difficulty, int mobCount) {
    std::vector<CombatMob> mobs;

    for (int i = 0; i < mobCount; ++i) {
        const MobType type = static_cast<MobType>(combatRandom(0, 3));

        CombatMob mob;
        mob.type = type;
        mob.health = hostileMobs.getHealth(type);
        mob.armor = hostileMobs.generateArmor(type, difficulty);
        mobs.push_back(mob);
    }

    const Inventory& inventory = player.getInventory();
    const int armorRating = playerArmorRating(inventory);

    clearConsole();
    std::cout << "A fight begins!\n\n";
    std::cout << "Steve - Health: " << player.getCurrentHealth() << "/20, Attack damage: " << player.getBaseDamage();

    const ArmorSet wornArmor = playerArmorSet(inventory);
    if (wornArmor != ARMOR_NONE) {
        std::cout << ", Armor rating: " << armorRating;
    }
    std::cout << '\n';

    for (int i = 0; i < static_cast<int>(mobs.size()); ++i) {
        std::cout << i + 1 << ". " << mobName(mobs[i].type) << " - Health: " << mobs[i].health << ", Attack damage: " << hostileMobs.getAttackDamage(mobs[i].type, difficulty);

        if (mobs[i].armor.material != ArmorMaterial::None) {
            std::cout << ", Armor rating: " << mobArmorRating(mobs[i].armor) << " (" << armorMaterialName(mobs[i].armor.material) << ')';
        }
        std::cout << '\n';
    }

    while (true) {
        bool anyAlive = false;
        for (const CombatMob& mob : mobs) {
            if (mob.health > 0.0) anyAlive = true;
        }

        if (!anyAlive) {
            std::cout << "\nYou defeated all the mobs.\n";
            std::cout << "1. Continue searching for mobs\n" << "2. Return to the actions list\n" << "Choice: ";

            std::string input;
            if (!std::getline(std::cin, input) || input != "1") {
                return false;
            }

            findMobs(difficulty);
            return false;
        }

        clearConsole();
        std::cout << "Steve - Health: " << player.getCurrentHealth() << "/20";
        if (wornArmor != ARMOR_NONE) {
            std::cout << ", Armor rating: " << armorRating;
        }
        std::cout << "\n";

        for (int i = 0; i < static_cast<int>(mobs.size()); ++i) {
            if (mobs[i].health <= 0.0) continue;

            std::cout << i + 1 << ". " << mobName(mobs[i].type) << " - Health: " << mobs[i].health << "/" << hostileMobs.getHealth(mobs[i].type);

            if (mobs[i].armor.material != ArmorMaterial::None) {
                std::cout << ", Armor rating: " << mobArmorRating(mobs[i].armor);
            }
            std::cout << '\n';
        }

        std::cout << "\n1. Attack\n2. Heal\n3. Flee\nChoice: ";
        std::string input;

        if (!std::getline(std::cin, input)) {
            return false;
        }

        if (input == "1") {
            int target = 0;
            int aliveCount = 0;
            int lastAlive = 0;

            for (int i = 0; i < static_cast<int>(mobs.size()); ++i) {
                if (mobs[i].health > 0.0) {
                    ++aliveCount;
                    lastAlive = i;
                }
            }

            if (aliveCount == 1) {
                target = lastAlive;
            } else {
                std::cout << "Which mob do you want to attack? ";
                std::string targetInput;
                if (!std::getline(std::cin, targetInput) || targetInput.size() != 1 || targetInput[0] < '1' || targetInput[0] > '0' + mobs.size()) {
                    std::cout << "Invalid target.\n";
                    continue;
                }

                target = targetInput[0] - '1';
                if (mobs[target].health <= 0.0) {
                    std::cout << "That mob has already been defeated.\n";
                    continue;
                }
            }

            Inventory& playerInventory = player.getInventory();
            InventoryItem weaponsAvailable[2];
            int weaponCount = 0;

            if (playerInventory.isEquipped(ITEM_WOOD_SWORD))
                weaponsAvailable[weaponCount++] = ITEM_WOOD_SWORD;
            if (playerInventory.isEquipped(ITEM_STONE_SWORD))
                weaponsAvailable[weaponCount++] = ITEM_STONE_SWORD;
            if (playerInventory.isEquipped(ITEM_IRON_SWORD))
                weaponsAvailable[weaponCount++] = ITEM_IRON_SWORD;
            if (playerInventory.isEquipped(ITEM_DIAMOND_SWORD))
                weaponsAvailable[weaponCount++] = ITEM_DIAMOND_SWORD;
            if (playerInventory.isEquipped(ITEM_WOOD_AXE))
                weaponsAvailable[weaponCount++] = ITEM_WOOD_AXE;
            if (playerInventory.isEquipped(ITEM_STONE_AXE))
                weaponsAvailable[weaponCount++] = ITEM_STONE_AXE;
            if (playerInventory.isEquipped(ITEM_IRON_AXE))
                weaponsAvailable[weaponCount++] = ITEM_IRON_AXE;
            if (playerInventory.isEquipped(ITEM_DIAMOND_AXE))
                weaponsAvailable[weaponCount++] = ITEM_DIAMOND_AXE;

            double attackDamage = player.getBaseDamage();

            if (weaponCount > 0) {
                for (int i = 0; i < weaponCount; ++i) {
                    std::cout << i + 1 << ". "
                        << itemName(weaponsAvailable[i]) << '\n';
                }
                std::cout << "Choose a weapon: ";

                std::string weaponInput;
                if (!std::getline(std::cin, weaponInput) || weaponInput.size() != 1 || weaponInput[0] < '1' || weaponInput[0] > '0' + weaponCount) {
                    std::cout << "Invalid weapon.\n";
                    continue;
                }

                const InventoryItem weapon = weaponsAvailable[weaponInput[0] - '1'];

                switch (weapon) {
                case ITEM_WOOD_SWORD: attackDamage = weapons.woodSword; break;
                case ITEM_STONE_SWORD: attackDamage = weapons.stoneSword; break;
                case ITEM_IRON_SWORD: attackDamage = weapons.ironSword; break;
                case ITEM_DIAMOND_SWORD: attackDamage = weapons.diamondSword; break;
                case ITEM_WOOD_AXE: attackDamage = weapons.woodAxe; break;
                case ITEM_STONE_AXE: attackDamage = weapons.stoneAxe; break;
                case ITEM_IRON_AXE: attackDamage = weapons.ironAxe; break;
                case ITEM_DIAMOND_AXE: attackDamage = weapons.diamondAxe; break;
                default: break;
                }
            }

            if (combatRandom(1, 100) <= player.getCritChance() * 100.0) {
                attackDamage *= 1.0 + player.getCritDamage();
                std::cout << "Critical hit!\n";
            }

            const ArmorSet enemyArmor = mobArmorSet(mobs[target].armor);
            if (enemyArmor != ARMOR_NONE) {
                const HostileMobType damageMob = toPlayerDamageMob(mobs[target].type);
                const DifficultyLevel damageDifficulty = toDifficultyLevel(difficulty);

                const double unarmoredDamage = player.getDamageTaken(damageMob, damageDifficulty, ARMOR_NONE);
                const double armoredDamage = player.getDamageTaken(damageMob, damageDifficulty, enemyArmor);

                if (unarmoredDamage > 0.0) {
                    attackDamage *= armoredDamage / unarmoredDamage;
                }
            }

            mobs[target].health -= attackDamage;
            if (mobs[target].health < 0.0) mobs[target].health = 0.0;

            std::cout << "You dealt " << attackDamage << " damage to the " << mobName(mobs[target].type) << ".\n";
        } else if (input == "2") {
            Inventory& playerInventory = player.getInventory();

            if (playerInventory.getItemCount(ITEM_RAW_BEEF) > 0) {
                std::cout << "1. Raw beef (heal 2)\n";
            }
            if (playerInventory.getItemCount(ITEM_STEAK) > 0) {
                std::cout << "2. Steak (heal 4)\n";
            }
            std::cout << "Choose food, or 0 to cancel: ";

            std::string foodInput;
            if (!std::getline(std::cin, foodInput)) return false;

            if (foodInput == "1" && playerInventory.eatItem(ITEM_RAW_BEEF)) {
                player.heal(2.0);
            } else if (foodInput == "2" && playerInventory.eatItem(ITEM_STEAK)) {
                player.heal(4.0);
            } else if (foodInput != "0") {
                std::cout << "You don't have that food.\n";
            }
        } else if (input == "3") {
            const int fleeChance =
                difficulty == 1 ? 80 : difficulty == 2 ? 60 : 40;

            if (combatRandom(1, 100) <= fleeChance) {
                std::cout << "You escaped the fight.\n";
                clearConsole();
                return false;
            }

            std::cout << "You failed to flee!\n";
        } else {
            std::cout << "Invalid choice.\n";
            continue;
        }

        bool anyAliveAfterPlayerTurn = false;
        for (const CombatMob& mob : mobs) {
            if (mob.health > 0.0) anyAliveAfterPlayerTurn = true;
        }
        if (!anyAliveAfterPlayerTurn) continue;

        for (CombatMob& mob : mobs) {
            if (mob.health <= 0.0) continue;

            const ArmorSet armor = playerArmorSet(player.getInventory());
            const double damage = hostileMobs.getAttackDamage(
                mob.type, difficulty);

            const double receivedDamage = player.getDamageTaken(
                toPlayerDamageMob(mob.type),
                toDifficultyLevel(difficulty),
                armor
            );

            player.takeDamage(receivedDamage);
            std::cout << mobName(mob.type) << " dealt "
                << receivedDamage << " damage.\n";

            if (player.getCurrentHealth() <= 0.0) {
                if (difficulty == 3) {
                    std::cout << "You were defeated on Hard mode.\n";
                    return true;
                }

                std::cout << "You were defeated, but you can respawn. " << "Your inventory has been lost.\n";
                player.respawn();
                return false;
            }

            (void)damage;
        }

        std::cout << "Press Enter to continue...";
        std::getline(std::cin, input);
    }
}

void GameText::craftItems() {
    while (true) {
        clearConsole();
        std::cout << "Craft items\n";
        std::cout << "0. Move back to the actions list.\n";

        const int recipeCount = static_cast<int>(sizeof(recipes) / sizeof(recipes[0]));

        for (int i = 0; i < recipeCount; ++i) {
            const CraftRecipe& recipe = recipes[i];

            std::cout << i + 1 << ". " << recipe.name << ": ";

            if (recipe.kind == RECIPE_COOK_STEAK) {
                int cookable = player.getInventory().getItemCount(ITEM_RAW_BEEF);

                if (cookable > 8) {
                    cookable = 8;
                }

                std::cout << cookable << " raw beef and 1 coal";

                if (cookable > 0 &&
                    player.getInventory().getItemCount(ITEM_COAL) > 0 && player.getInventory().canAddItem(ITEM_STEAK, cookable)) {
                    std::cout << " (all materials collected. Input \"" << i + 1 << "\" to choose how many to cook.)";
                } else {
                    std::cout << " (not enough raw beef or coal)";
                }
            } else {
                std::cout << recipe.materialAmount << ' ' << itemName(recipe.material);

                if (recipe.secondAmount > 0) {
                    std::cout << " and " << recipe.secondAmount << ' ' << itemName(recipe.secondMaterial);
                }

                if (player.getInventory().canCraft(recipe.material, recipe.materialAmount, recipe.secondMaterial, recipe.secondAmount, recipe.result, recipe.resultAmount)) {
                    std::cout << " (all materials collected. Input \"" << i + 1 << "\" to confirm the crafting choice.)";
                } else if (
                    player.getInventory().getItemCount(recipe.result) > 0) {
                    std::cout << " (already owned)";
                } else {
                    std::cout << " (not enough materials)";
                }
            }

            std::cout << '\n';
        }

        std::cout << "Crafting choice: ";

        std::string input;
        if (!std::getline(std::cin, input)) {
            return;
        }

        input = normalizeInput(input);

        if (input.empty()) {
            std::cout << "No answer was received. Enter a crafting choice.\n";
            continue;
        }

        int choice = -1;

        if (!parseNumber(input, choice) || choice < 0 || choice > recipeCount) {
            std::cout << "Invalid choice. Please try again.\n";
            continue;
        }

        if (choice == 0) {
            clearConsole();
            return;
        }

        const CraftRecipe& recipe = recipes[choice - 1];

        if (recipe.kind == RECIPE_COOK_STEAK) {
            int maximum = player.getInventory().getItemCount(ITEM_RAW_BEEF);

            if (maximum > 8) {
                maximum = 8;
            }

            if (player.getInventory().getItemCount(ITEM_COAL) < 1 || maximum < 1 || player.getInventory().getRemainingSpace(ITEM_STEAK) < maximum) {
                std::cout << "Not enough raw beef or coal to cook steak.\n";
                continue;
            }

            std::cout << "How many raw beef would you like to cook (1-" << maximum << ")? ";

            std::string amountInput;
            if (!std::getline(std::cin, amountInput)) {
                return;
            }

            amountInput = normalizeInput(amountInput);

            int amount = 0;
            if (!parseNumber(amountInput, amount) || amount < 1 || amount > maximum) {
                std::cout << "Invalid choice. Please try again.\n";
                continue;
            }

            if (player.getInventory().craft(ITEM_RAW_BEEF, amount, ITEM_COAL, 1, ITEM_STEAK, amount)) {
                std::cout << "Cooked " << amount << " steak.\n";
            } else {
                std::cout << "Not enough inventory space to cook steak.\n";
            }
        } else if (player.getInventory().craft(recipe.material, recipe.materialAmount, recipe.secondMaterial, recipe.secondAmount, recipe.result, recipe.resultAmount)) {
            std::cout << "Crafted " << recipe.name << ".\n";
        } else {
            std::cout << "Unable to craft that item. " << "Check materials and inventory space.\n";
        }

        std::cout << "Press Enter to continue...";
        std::getline(std::cin, input);
    }
}

void GameText::lookInInventory() {
    while (true) {
        clearConsole();
        std::cout << "Inventory\n";

        int displayedItems = 0;
        int itemNumbers[sizeof(inventoryItems) / sizeof(inventoryItems[0])];

        const int inventoryItemCount = static_cast<int>(sizeof(inventoryItems) / sizeof(inventoryItems[0]));

        for (int i = 0; i < inventoryItemCount; ++i) {
            const InventoryItem item = inventoryItems[i];
            const int count = player.getInventory().getItemCount(item);

            if (count == 0) {
                continue;
            }

            ++displayedItems;
            itemNumbers[displayedItems - 1] = i;

            std::cout << displayedItems << ". ";

            if (item <= ITEM_DIAMOND) {
                std::cout << count << ' ' << itemName(item);
            } else {
                std::cout << itemName(item);

                if (player.getInventory().isEquipped(item)) {
                    std::cout << " (equipped)";
                } else {
                    std::cout << ": Equip or drop?";
                }
            }

            if (item == ITEM_RAW_BEEF || item == ITEM_STEAK) {
                std::cout << " (Eat or drop?)";
            } else if (item <= ITEM_DIAMOND) {
                std::cout << " (Drop?)";
            }

            std::cout << '\n';
        }

        std::cout << "0. Move back to the actions list.\n";
        std::cout << "Inventory choice (enter a number and, when needed, " << "equip, eat, or drop): ";

        std::string input;
        if (!std::getline(std::cin, input)) {
            return;
        }

        input = normalizeInput(input);

        if (input.empty()) {
            std::cout << "No answer was received. " << "Enter an inventory choice.\n";
            continue;
        }

        std::istringstream parser(input);
        int choice = -1;
        std::string action;
        std::string extra;

        if (!(parser >> choice)) {
            std::cout << "Invalid choice. Please try again.\n";
            continue;
        }

        parser >> action;

        if (parser >> extra || choice < 0 || choice > displayedItems) {
            std::cout << "Invalid choice. Please try again.\n";
            continue;
        }

        if (choice == 0) {
            if (!action.empty()) {
                std::cout << "Invalid choice. Please try again.\n";
                continue;
            }

            clearConsole();
            return;
        }

        if (action.empty()) {
            std::cout << "Enter equip, eat, or drop after the item number.\n";
            continue;
        }

        const InventoryItem item = inventoryItems[itemNumbers[choice - 1]];
        Inventory& inventory = player.getInventory();

        if (action == "equip" || action == "equipped" || action == "equipping") {
            if (inventory.equip(item)) {
                std::cout << itemName(item) << " equipped.\n";
            } else {
                std::cout << "That item cannot be equipped.\n";
            }
        } else if (
            action == "drop" || action == "dropped" || action == "dropping") {
            if (inventory.isEquipped(item)) {
                std::cout << "Equipped items cannot be dropped.\n";
            } else if (inventory.dropItem(item)) {
                std::cout << itemName(item) << " dropped.\n";
            } else {
                std::cout << "That item cannot be dropped.\n";
            }
        } else if (
            action == "eat" || action == "ate" || action == "eating") {
            if (inventory.eatItem(item)) {
                std::cout << itemName(item) << " consumed.\n";
            } else {
                std::cout << "That item cannot be eaten.\n";
            }
        } else {
            std::cout << "Invalid choice. Please try again.\n";
        }

        std::cout << "Press Enter to continue...";
        std::getline(std::cin, input);
    }
}

bool GameText::gameRun(int difficulty) {
#ifdef _WIN32
    Sleep(3000);
    std::system("cls");
#else
    sleep(3);
    std::system("clear");
#endif

    std::cout << "==========================================\n";
    std::cout << "\tWelcome to your own world!\n";
    std::cout << "==========================================\n";

    if (difficulty == 1) {
        std::cout << "Difficulty: Easy\n";
    } else if (difficulty == 2) {
        std::cout << "Difficulty: Normal\n";
    } else if (difficulty == 3) {
        std::cout << "Difficulty: Hard\n";
    }

    std::cout << "\nYour adventure begins...\n";

    const std::string numberWords[] = {
        "one", "two", "three", "four", "five"
    };

    std::string input;

    while (true) {
        std::cout << "What would you like to do?\n";

        for (const GameAction& action : actions) {
            std::cout << action.number << ". " << action.description << '\n';
        }

        std::cout << "Choice: ";

        if (!std::getline(std::cin, input)) {
            return false;
        }

        const std::string choice = normalizeInput(input);

        if (choice.empty()) {
            std::cout << "Please select an action choice.\n\n";
            continue;
        }

        int selectedAction = 0;
        int wordIndex = 0;

        for (const GameAction& action : actions) {
            if (choice == std::to_string(action.number) || choice == numberWords[wordIndex]) {
                selectedAction = action.number;
                break;
            }

            ++wordIndex;
        }

        if (selectedAction == 0) {
            std::cout << "Invalid choice. " << "Please choose any of the numbered actions.\n\n";
            continue;
        }

        if (selectedAction == 1) {
            gatherSupplies();

            if (combatRandom(1, 100) <= 20) {
                std::cout << "A mob surprised you!\n";
                const int mobCount = combatRandom(1, 100) <= 20 ? 2 : 1;
                if (fightMobs(difficulty, mobCount)) return true;
            }
        } else if (selectedAction == 2) {
            craftItems();
        } else if (selectedAction == 3) {
            lookInInventory();
        } else if (selectedAction == 4) {
            findMobs(difficulty);
        } else if (selectedAction == 5) {
            return false;
        }
    }
}