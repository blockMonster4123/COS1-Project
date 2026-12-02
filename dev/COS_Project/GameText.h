#pragma once
#include <string>
#include <vector>

struct GameAction {
    int number;
    std::string description;
};

class GameText {
public:
    void gameRun(int difficulty);

private:
    std::vector<GameAction> actions {
        { 1, "Gather supplies" },
        { 2, "Craft items" },
        { 3, "Look in your inventory" },
        { 4, "Find mobs to fight" },
        { 5, "Exit the world" }
    };
};