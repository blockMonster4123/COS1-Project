#include "IntroductionText.h"
#include <cctype>
#include <iostream>
#include <string>

static std::string normalizeInput(const std::string& input) {
    std::string normalized;

    for (unsigned char character : input) {
        const bool isLetter = (character >= 'A' && character <= 'Z') || (character >= 'a' && character <= 'z');
        const bool isDigit = character >= '0' && character <= '9';

        if (isLetter || isDigit) {
            normalized += static_cast<char>(std::tolower(character));
        }
    }

    return normalized;
}

int IntroductionText::run() {
    int difficultyChoice = 0;
    std::string input;

    std::cout << "==================================================================\n";
    std::cout << "\tWelcome to Textcraft: A Console Survival Adventure\n";
    std::cout << "==================================================================\n\n";

    while (true) {
        while (difficultyChoice == 0) {
            std::cout << "What difficulty would you like to play?\n";

            for (const DifficultyOption& difficulty : difficulties) {
                std::cout << difficulty.number << ". "
                    << difficulty.name << '\n';
            }

            std::cout << "Choice: ";

            if (!std::getline(std::cin, input)) {
                return 0;
            }

            const std::string choice = normalizeInput(input);

            for (const DifficultyOption& difficulty : difficulties) {
                for (const std::string& accepted : difficulty.acceptedNames) {
                    if (choice == accepted) {
                        difficultyChoice = difficulty.number;
                        break;
                    }
                }

                if (difficultyChoice != 0) {
                    break;
                }
            }

            if (difficultyChoice == 0) {
                std::cout
                    << "Invalid choice. Please enter 1, 2, or 3 "
                    "(one, two, or three).\n\n";
            }
        }

        std::string difficultyName;

        for (const DifficultyOption& difficulty : difficulties) {
            if (difficulty.number == difficultyChoice) {
                difficultyName = difficulty.name;
                break;
            }
        }

        std::cout << "You chose " << difficultyName << " mode. Is this right (Y/N): ";

        std::string confirmation;

        while (true) {
            if (!std::getline(std::cin, confirmation)) {
                return 0;
            }

            const std::string answer = normalizeInput(confirmation);

            if (answer.empty()) {
                std::cout << "No answer was received.\n";
                std::cout << "Is this right (Y/N): ";
            } else if (answer == "y" || answer == "yes") {
                std::cout << "\n================================\n";
                std::cout << "\tLoading world...\n";
                std::cout << "================================\n";
                return difficultyChoice;
            } else if (answer == "n" || answer == "no") {
                difficultyChoice = 0;
                std::cout << '\n';
                break;
            } else {
                std::cout << "Yes or no answer wasn't provided.\n";
                std::cout << "Is this right (Y/N): ";
            }
        }
    }
}