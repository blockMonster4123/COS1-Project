#include <iostream>
#include <limits>

int main() {
    int difficultyChoice = 0;
    char difficultyConfirmation = 'N';

    std::cout << "==================================================================" << std::endl;
    std::cout << "\tWelcome to Textcraft: A Console Survival Adventure" << std::endl;
    std::cout << "==================================================================\n" << std::endl;

    while (true) {
        do {
            std::cout << "What difficulty would you like to play?" << std::endl;
            std::cout << "1. Easy" << std::endl;
            std::cout << "2. Normal" << std::endl;
            std::cout << "3. Hard" << std::endl;
            std::cout << "Choice: ";

            if (!(std::cin >> difficultyChoice)) {
                std::cout << "Invalid choice. Please enter 1, 2, or 3.\n\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                difficultyChoice = 0;
            } else if (difficultyChoice < 1 || difficultyChoice > 3) {
                std::cout << "Invalid choice. Please enter 1, 2, or 3.\n\n";
            }
        } while (difficultyChoice < 1 || difficultyChoice > 3);

        if (difficultyChoice == 1) {
            std::cout << "You chose Easy mode.";
        } else if (difficultyChoice == 2) {
            std::cout << "You chose Normal mode.";
        } else {
            std::cout << "You chose Hard mode.";
        }

        do {
            std::cout << " Is this right (Y/N): ";
            std::cin >> difficultyConfirmation;

            if (difficultyConfirmation == 'y') {
                difficultyConfirmation = 'Y';
            } else if (difficultyConfirmation == 'n') {
                difficultyConfirmation = 'N';
            }

            if (difficultyConfirmation != 'Y' && difficultyConfirmation != 'N') {
                std::cout << "Please enter Y or N.\n";
            }
        } while (difficultyConfirmation != 'Y' &&
            difficultyConfirmation != 'N');

        if (difficultyConfirmation == 'Y') {
            break;
        }

        std::cout << '\n';
    }

    std::cout << "\n================================" << std::endl;
    std::cout << "\tLoading world..." << std::endl;
    std::cout << "================================" << std::endl;

    return 0;   
}