#include <iostream>
#include <limits>

int main() {
    int difficultyConfirmation;
    int difficultyChoice = 0;

    std::cout << "==================================================================" << std::endl;
    std::cout << "\tWelcome to Textcraft: A Console Survival Adventure" << std::endl;
    std::cout << "==================================================================\n" << std::endl;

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
        std::cout << "You chose Easy mode. Is this right (Y/N): ";
        std::cin >> difficultyConfirmation;
        std::cout << "\nLoading world..." << std::endl;
    }
    else if (difficultyChoice == 2) {
        std::cout << "You chose Normal mode. Is this right (Y/N): ";
        std::cin >> difficultyConfirmation;
        std::cout << "\nLoading world..." << std::endl;
    }
    else {
        std::cout << "You chose Hard mode. Is this right (Y/N): ";
        std::cin >> difficultyConfirmation;
        std::cout << "\nLoading world..." << std::endl;
    }
    return 0;

    
}