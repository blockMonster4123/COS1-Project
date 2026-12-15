#include "GameText.h"
#include <cstdlib>
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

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
    case RESOURCE_LEATHER:     return "leather";
    case RESOURCE_RAW_BEEF:    return "raw beef";
    case RESOURCE_WOOD:        return "wood";
    case RESOURCE_COBBLESTONE: return "cobblestone";
    case RESOURCE_COAL:        return "coal";
    case RESOURCE_IRON:        return "iron";
    case RESOURCE_DIAMOND:     return "diamond";
    default:                   return "supplies";
    }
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

void GameText::gameRun(int difficulty) {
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
            return;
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
            std::cout << "Invalid choice. Please choose any of the numbered actions.\n\n";
            continue;
        }

        if (selectedAction == 1) {
            gatherSupplies();
        } else if (selectedAction == 5) {
            return;
        } else {
            std::cout << "That action is not implemented yet.\n\n";
        }
    }
}