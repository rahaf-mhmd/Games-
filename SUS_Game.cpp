#include "SUS_Game.h"
#include <limits>
#include <optional>
#include <iostream>
#include <string>

// ================= SUS BOARD =================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {

    for (auto& row : owners) {
        row.fill(-1);
    }
}

bool SUSBoard::is_full() const {
    return n_moves == 9;
}

// Only lines through the cell just placed can contain a new S-U-S
int SUSBoard::count_sus_sequences(int row, int col) const {
    int count = 0;

    // row
    if (board[row][0] == 'S' && board[row][1] == 'U' && board[row][2] == 'S')
        count++;

    // column
    if (board[0][col] == 'S' && board[1][col] == 'U' && board[2][col] == 'S')
        count++;

    // main diagonal
    if (row == col &&
        board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S')
        count++;

    // anti diagonal
    if (row + col == 2 &&
        board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S')
        count++;

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {

    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, col))
        return false;

    if (board[row][col] != BLANK)
        return false;

    // Player 1 uses S, Player 2 uses U
    int playerIndex = n_moves % 2;
    char expectedSymbol = (playerIndex == 0) ? 'S' : 'U';

    if (symbol != expectedSymbol)
        return false;

    board[row][col] = symbol;
    owners[row][col] = playerIndex;
    n_moves++;

    scores[playerIndex] += count_sus_sequences(row, col);

    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {

    int row = move.get_x();
    int col = move.get_y();

    if (!in_bounds(row, col))
        return false;

    if (board[row][col] == BLANK)
        return false;

    // Remove the points this cell earned before clearing it
    int playerIndex = owners[row][col];
    scores[playerIndex] -= count_sus_sequences(row, col);

    board[row][col] = BLANK;
    owners[row][col] = -1;
    n_moves--;

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {

    if (!is_full())
        return false;

    int playerIndex = (player.get_symbol() == 'S') ? 0 : 1;

    return scores[playerIndex] > scores[1 - playerIndex];
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {

    if (!is_full())
        return false;

    int playerIndex = (player.get_symbol() == 'S') ? 0 : 1;

    return scores[playerIndex] < scores[1 - playerIndex];
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {

    if (!is_full())
        return false;

    return scores[0] == scores[1];
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {

    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>>
SUSBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (board[row][col] == BLANK) {
                moves.emplace_back(row, col, symbol);
            }
        }
    }

    return moves;
}

int SUSBoard::get_score(int playerIndex) const {

    if (playerIndex < 0 || playerIndex > 1)
        return 0;

    return scores[playerIndex];
}

void SUSBoard::display_scores() const {

    std::cout << "\n========== SUS SCORES ==========\n";
    std::cout << "Player 1 (S): " << scores[0] << "\n";
    std::cout << "Player 2 (U): " << scores[1] << "\n";
    std::cout << "================================\n";
}

// ================= SUS SMART AI =================

SUSMinimaxPlayer::SUSMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char SUSMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}

int SUSMinimaxPlayer::ai_index() const {
    return (this->symbol == 'S') ? 0 : 1;
}

// Returns (AI score - opponent score) when the game ends
int SUSMinimaxPlayer::minimax(SUSBoard& sim_board, bool is_maximizing) const {

    if (sim_board.get_n_moves() == 9) {
        int me = ai_index();
        return sim_board.get_score(me) - sim_board.get_score(1 - me);
    }

    char sym = is_maximizing ? this->symbol : opponent_symbol();
    int best_score = is_maximizing
        ? std::numeric_limits<int>::min()
        : std::numeric_limits<int>::max();

    for (const auto& move : sim_board.get_valid_moves(sym)) {
        sim_board.update_board(move);
        int score = minimax(sim_board, !is_maximizing);
        sim_board.undo_move(move);

        if (is_maximizing)
            best_score = std::max(best_score, score);
        else
            best_score = std::min(best_score, score);
    }

    return best_score;
}

std::optional<bgf::Move<char>> SUSMinimaxPlayer::choose_move() {

    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim = board->clone();
    if (!sim) return std::nullopt;

    SUSBoard* sim_board = static_cast<SUSBoard*>(sim.get());

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ================= SUS CONSOLE UI =================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
SUSConsoleUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {

        std::string name;

        std::cout << "Enter Player " << i + 1 << " name: ";
        std::getline(std::cin >> std::ws, name);

        char symbol = (i == 0) ? 'S' : 'U';

        std::cout << "\nPlayer " << i + 1
            << " will use: " << symbol << "\n";

        std::cout << "Choose player type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n";
        std::cout << "3. Smart AI\n";
        std::cout << "> ";

        int choice;

        while (!(std::cin >> choice) || choice < 1 || choice > 3) {

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Invalid choice. Enter 1, 2 or 3: ";
        }

        if (choice == 1) {
            players[i] = std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }
        else if (choice == 2) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }
        else {
            players[i] = std::make_shared<SUSMinimaxPlayer>(
                name, symbol
            );
        }
    }

    return players;
}

std::optional<bgf::Move<char>>
SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int row, col;

    std::cout << "\n" << player.get_name()
        << " (" << player.get_symbol() << ") turn\n";

    std::cout << "Enter row (0-2) and column (0-2): ";

    if (!(std::cin >> row >> col)) {

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        return std::nullopt;
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}