#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Obstacles_Tic_Tac_Toe.h"
#include "Misere Tic Tac Toe.h"
#include "Diamond Tic Tac Toe.h"
#include "Numerical_Tic_Tac_Toe.h"
#include "4x4Tic-Tac-Toe.h"
#include "pyramidTic-Tac-Toe.h"
#include "Word Tic Tac Toe.h"
#include "5x5 Tic Tac Toe.h"
#include "Infinity Tic Tac Toe.h"
#include "SUS_Game.h"
#include "Four in a row.h"
#include <iostream>
#include <limits>

void play_xo() 
{
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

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

void play_Misere()
{
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Diamond()
{
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_FourByFour()
{
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Pyramid()
{
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_SUS()
{
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Four_in_a_row()
{
    auto ui = std::make_shared<FourInRowUI>();
    auto board = std::make_shared<FourInRowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Word()
{
    run_word_tictactoe();
}

void play_FiveByFive()
{
    run_five_by_five_game();
}

void play_Infinity()
{
    run_infinity_tictactoe();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "0. Classic XO Game\n"
            << "1. Obstacles Tic Tac Toe\n"
            << "2. Numerical Tic Tac Toe\n"
            << "3. Misere Tic Tac Toe\n"
            << "4. Diamond Tic Tac Toe\n"
            << "5. 4x4 Tic Tac Toe\n"
            << "6. Pyramid Tic Tac Toe\n"
            << "7. Word Tic Tac Toe\n"
            << "8. 5x5 Tic Tac Toe\n"
            << "9. Four in a row\n"
            << "10. SUS\n"
            << "11. Infinity Tic Tac Toe\n"
            << "12. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 12) break;

        switch (choice) {
        case 0:
            play_xo();
            break; 
        case 1:
            play_Obstacles();
            break;
        case 2: 
            play_Numerical();
            break;
        case 3:
            play_Misere();
            break; 
        case 4: 
            play_Diamond(); 
            break; 
        case 5:
            play_FourByFour();
            break;
        case 6:
            play_Pyramid();
            break;
        case 7:
            play_Word();
            break;
        case 8:
            play_FiveByFive();
            break;
        case 9:
            play_Four_in_a_row(); 
            break; 
        case 10:
            play_SUS(); 
            break; 
        case 11:
            play_Infinity();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}