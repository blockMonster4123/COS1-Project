#pragma once
#include "FightText.h"
#include "PlayerSteve.h"
#include "Resources.h"
#include <string>
#include <vector>

struct GameAction {
    int number;
    std::string description;
};

class GameText {
public:
    GameText();
    bool gameRun(int difficulty);

private:
    void gatherSupplies();
    void craftItems();
    void lookInInventory();
    void clearConsole();

    PlayerSteve player;
    Resources resources;
    FightText fightText;

    std::vector<GameAction> actions{
        { 1, "Gather supplies" },
        { 2, "Craft items" },
        { 3, "Look in your inventory" },
        { 4, "Find mobs to fight" },
        { 5, "Exit the world" }
    };
};