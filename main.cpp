#include "BoardGame_Framework.h"
#include "Obstacles_Tic_Tac_Toe.h"
#include "Numerical_Tic_Tac_Toe.h"
#include <iostream>

void play_Obstacles()
{
    auto ui = std::make_shared<ObstaclesConsoleUI>();
    auto board = std::make_shared<ObstaclesBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Numerical()
{
    auto ui = std::make_shared<NumUI>();
    auto board = std::make_shared<NumBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

int main() 
{
    while (true) 
    {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Numerical_Tic Tac Toe\n"
            << "2. Obstacles_Tic_Tac_Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) 
        {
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

        switch (choice) 
        {
        case 1:
            play_Numerical();
            break;
        case 2:
            play_Obstacles; 
            break;
        default:    
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
