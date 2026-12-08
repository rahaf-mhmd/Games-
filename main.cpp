#include "BoardGame_Framework.h"
#include <iostream>
#include <limits>
#include <memory>

void start_numerical_game();
// void start_memory_game();
int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Numerical_Tic Tac Toe\n"
            << "2. memory game\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0)
        {
            std::cout << "Thanks for playing!\n";
            break;
        }

        switch (choice) {
        case 1:
            start_numerical_game();
            break;
        case 2:
            // start_memory_game();
            break;
        default:    
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
