#include "BoardGame_Framework.h"
#include "Numerical_TicTacToe.h"
#include "Obstacles.h"
#include "FiveByFive_TicTacToe.h"
#include "Word_TicTacToe.h"
#include "Infinity_TicTacToe.h"

#include <iostream>
#include <limits>
#include <memory>

void start_obstacles_game();

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Numerical Tic-Tac-Toe\n"
            << "2. Obstacles Game\n"
            << "5. 5x5 Tic-Tac-Toe\n"
            << "6. Word Tic-Tac-Toe\n"
            << "11. Infinity Tic-Tac-Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            std::cout << "Thanks for playing!\n";
            break;
        }

        switch (choice) {
        case 1:
            start_numerical_game();
            break;

        case 2:
            start_obstacles_game();
            break;

        case 5:
            run_five_by_five_game();
            break;

        case 6:
            run_word_tictactoe();
            break;

        case 11:
            run_infinity_tictactoe();
            break;

        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    return 0;
}