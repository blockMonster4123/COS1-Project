#pragma once
#include "PlayerSteve.h"
#include "Resources.h"
#include "HostileMobs.h"
#include "Weapons.h"
#include <string>
#include <vector>

struct GameAction {
    int number;
    std::string description;
};

class GameText {
public:
    bool gameRun(int difficulty);

private:
    void gatherSupplies();
    void craftItems();
    void lookInInventory();
    void clearConsole();

    void findMobs(int difficulty);
    bool fightMobs(int difficulty, int mobCount);
    HostileMobs hostileMobs;
    Weapons weapons;

    PlayerSteve player;
    Resources resources;

    std::vector<GameAction> actions{
        { 1, "Gather supplies" },
        { 2, "Craft items" },
        { 3, "Look in your inventory" },
        { 4, "Find mobs to fight" },
        { 5, "Exit the world" }
    };
};