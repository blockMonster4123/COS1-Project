#include "GameText.h"
#include <cstdlib>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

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
    }
    else if (difficulty == 2) {
        std::cout << "Difficulty: Normal\n";
    }
    else if (difficulty == 3) {
        std::cout << "Difficulty: Hard\n";
    }

    std::cout << "\nYour adventure begins...\n";
    std::cout << "What would you like to do?\n";
    std::cout << "1. Gather supplies" << std::endl;
    std::cout << "2. Craft items" << std::endl;
    std::cout << "3. Look in your inventory" << std::endl;
    std::cout << "4. Find mobs to fight" << std::endl;
    std::cout << "5. Exit the world" << std::endl;
}