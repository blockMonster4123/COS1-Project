#include "FightText.h"
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

struct CombatMob {
    MobType type;
    double health;
    MobArmor armor;
};

static std::string formatCombatNumber(double value) {
    std::ostringstream formatted;
    formatted << std::fixed << std::setprecision(2) << value;
    return formatted.str();
}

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

    return (armor.helmet ? helmet : 0) + (armor.chestplate ? chestplate : 0) + (armor.leggings ? leggings : 0) + (armor.boots ? boots : 0);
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

static const char* weaponName(InventoryItem item) {
    switch (item) {
    case ITEM_WOOD_SWORD: return "Wood sword";
    case ITEM_STONE_SWORD: return "Stone sword";
    case ITEM_IRON_SWORD: return "Iron sword";
    case ITEM_DIAMOND_SWORD: return "Diamond sword";
    case ITEM_WOOD_AXE: return "Wood axe";
    case ITEM_STONE_AXE: return "Stone axe";
    case ITEM_IRON_AXE: return "Iron axe";
    case ITEM_DIAMOND_AXE: return "Diamond axe";
    default: return "Unknown weapon";
    }
}

FightText::FightText(PlayerSteve& player) : player(player) {}

void FightText::clearConsole() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

bool FightText::trySurpriseFight(int difficulty) {
    if (combatRandom(1, 100) > 20) {
        return false;
    }

    std::cout << "A mob surprised you!\n";
    const int mobCount = combatRandom(1, 100) <= 20 ? 2 : 1;
    return fightMobs(difficulty, mobCount);
}

bool FightText::findMobs(int difficulty) {
    if (combatRandom(1, 100) > 70) {
        std::cout << "You searched, but found no mobs.\n\n";
        return false;
    }

    const int mobCount = combatRandom(1, 100) <= 20 ? 2 : 1;
    return fightMobs(difficulty, mobCount);
}

bool FightText::fightMobs(int difficulty, int mobCount) {
    std::vector<CombatMob> mobs;

    for (int i = 0; i < mobCount; ++i) {
        const MobType type = static_cast<MobType>(combatRandom(0, 3));
        mobs.push_back({ type, static_cast<double>(hostileMobs.getHealth(type)), hostileMobs.generateArmor(type, difficulty) });
    }

    const Inventory& inventory = player.getInventory();
    const int armorRating = playerArmorRating(inventory);
    const ArmorSet wornArmor = playerArmorSet(inventory);

    clearConsole();
    std::cout << "A fight begins!\n\n";
    std::cout << "Steve - Health: " << formatCombatNumber(player.getCurrentHealth()) << "/20, Attack damage: " << formatCombatNumber(player.getBaseDamage());

    if (wornArmor != ARMOR_NONE) {
        std::cout << ", Armor rating: " << armorRating;
    }
    std::cout << '\n';

    for (int i = 0; i < static_cast<int>(mobs.size()); ++i) {
        std::cout << i + 1 << ". " << mobName(mobs[i].type) << " - Health: " << formatCombatNumber(mobs[i].health) << ", Attack damage: " << formatCombatNumber(hostileMobs.getAttackDamage(mobs[i].type, difficulty));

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

            while (true) {
                std::cout << "1. Continue searching for mobs\n";
                std::cout << "2. Return to the actions list\n";
                std::cout << "Choice: ";

                std::string input;
                if (!std::getline(std::cin, input)) {
                    clearConsole();
                    return false;
                }

                if (input == "1") {
                    return findMobs(difficulty);
                }

                if (input == "2") {
                    clearConsole();
                    return false;
                }

                if (input.empty()) {
                    std::cout << "No answer was provided. Please try again.\n";
                } else {
                    std::cout << "Invalid answer. Please try again.\n";
                }
            }
        }

        clearConsole();
        std::cout << "Steve - Health: " << formatCombatNumber(player.getCurrentHealth()) << "/20";
        if (wornArmor != ARMOR_NONE) {
            std::cout << ", Armor rating: " << armorRating;
        }
        std::cout << '\n';

        for (int i = 0; i < static_cast<int>(mobs.size()); ++i) {
            if (mobs[i].health <= 0.0) continue;

            std::cout << i + 1 << ". " << mobName(mobs[i].type) << " - Health: " << formatCombatNumber(mobs[i].health) << "/" << formatCombatNumber(hostileMobs.getHealth(mobs[i].type));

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
            InventoryItem weaponsAvailable[8];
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
                    std::cout << i + 1 << ". " << weaponName(weaponsAvailable[i]) << '\n';
                }
                std::cout << "Choose a weapon: ";

                std::string weaponInput;
                if (!std::getline(std::cin, weaponInput) || weaponInput.size() != 1 || weaponInput[0] < '1' || weaponInput[0] > '0' + weaponCount) {
                    std::cout << "Invalid weapon.\n";
                    continue;
                }

                switch (weaponsAvailable[weaponInput[0] - '1']) {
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

            std::cout << "You dealt " << formatCombatNumber(attackDamage) << " damage to the " << mobName(mobs[target].type) << ".\n";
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

        for (const CombatMob& mob : mobs) {
            if (mob.health <= 0.0) continue;

            const ArmorSet armor = playerArmorSet(player.getInventory());
            const double receivedDamage = player.getDamageTaken(toPlayerDamageMob(mob.type), toDifficultyLevel(difficulty), armor);

            player.takeDamage(receivedDamage);
            std::cout << mobName(mob.type) << " dealt " << formatCombatNumber(receivedDamage) << " damage.\n";

            if (player.getCurrentHealth() <= 0.0) {
                if (difficulty == 3) {
                    std::cout << "You were defeated on Hard mode. The world will be deleted.\n" << std::flush;
                    std::this_thread::sleep_for(std::chrono::seconds(4));
                    return true;
                }

                std::cout << "You were defeated, but you can respawn. " << "Your inventory has been lost.\n";
                player.respawn();
                return false;
            }
        }

        std::cout << "Press Enter to continue...";
        std::getline(std::cin, input);
    }
}