#include "GameText.h"
#include "IntroductionText.h"
#include "WorldSave.h"
#include <iostream>
#include <string>

int main() {
    WorldSaveManager saveManager;
    std::string error;

    if (!saveManager.load(error)) {
        std::cerr << "Could not load world saves: " << error << '\n';
        return 1;
    }

    while (true) {
        IntroductionText introduction;
        WorldSave selectedWorld;
        std::size_t selectedWorldIndex = WorldSaveManager::noWorldIndex();

        if (!introduction.run(
            saveManager, selectedWorld, selectedWorldIndex)) {
            return 0;
        }

        GameText game;
        const bool diedOnHard = game.gameRun(selectedWorld);

        if (diedOnHard) {
            if (selectedWorldIndex != WorldSaveManager::noWorldIndex()) {
                if (!saveManager.eraseWorld(selectedWorldIndex)) {
                    std::cerr << "Could not remove the defeated world save.\n";
                    return 1;
                }
            }
        } else if (selectedWorldIndex == WorldSaveManager::noWorldIndex()) {
            saveManager.addWorld(selectedWorld);
        } else if (!saveManager.updateWorld(selectedWorldIndex, selectedWorld)) {
            std::cerr << "Could not update the selected world save.\n";
            return 1;
        }

        if (!saveManager.save(error)) {
            std::cerr << "Could not save worlds: " << error << '\n';
            return 1;
        }
    }
}