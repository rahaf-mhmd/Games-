#include "Four in a row.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

FourInRowBoard::FourInRowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

int FourInRowBoard::get_available_row(int col) const {

    if (col < 0 || col >= COLS)
        return -1;

    for (int row = ROWS - 1; row >= 0; row--) {
        if (board[row][col] == BLANK)
            return row;
    }

    return -1;
}

bool FourInRowBoard::check_four(int row, int col, char symbol) const {

    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int d = 0; d < 4; d++) {

        int dr = directions[d][0];
        int dc = directions[d][1];

        int count = 1;

        for (int i = 1; i < 4; i++) {
            int r = row + dr * i;
            int c = col + dc * i;

            if (!in_bounds(r, c) || board[r][c] != symbol)
                break;

            count++;
        }

        for (int i = 1; i < 4; i++) {
            int r = row - dr * i;
            int c = col - dc * i;

            if (!in_bounds(r, c) || board[r][c] != symbol)
                break;

            count++;
        }

        if (count >= 4)
            return true;
    }

    return false;
}

bool FourInRowBoard::update_board(const bgf::Move<char>& move) {

    int col = move.get_y();
    char symbol = move.get_symbol();

    if (symbol != 'X' && symbol != 'O')
        return false;

    if (col < 0 || col >= COLS)
        return false;

    int row = get_available_row(col);

    if (row == -1)
        return false;

    board[row][col] = symbol;
    n_moves++;

    return true;
}

// Removes the top piece in the move's column
bool FourInRowBoard::undo_move(const bgf::Move<char>& move) {

    int col = move.get_y();

    if (col < 0 || col >= COLS)
        return false;

    for (int row = 0; row < ROWS; row++) {

        if (board[row][col] != BLANK) {
            board[row][col] = BLANK;
            n_moves--;
            return true;
        }
    }

    return false;
}

bool FourInRowBoard::is_win(const bgf::Player<char>& player) const {

    char symbol = player.get_symbol();

    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {

            if (board[row][col] == symbol && check_four(row, col, symbol))
                return true;
        }
    }

    return false;
}

bool FourInRowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == ROWS * COLS;
}

std::unique_ptr<bgf::Board<char>> FourInRowBoard::clone() const {
    return std::make_unique<FourInRowBoard>(*this);
}

std::vector<bgf::Move<char>>
FourInRowBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    for (int col = 0; col < COLS; col++) {

        int row = get_available_row(col);

        if (row != -1)
            moves.emplace_back(row, col, symbol);
    }

    return moves;
}

FourInRowMinimaxPlayer::FourInRowMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FourInRowMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

// Heuristic score for positions that are not finished yet
int FourInRowMinimaxPlayer::evaluate(const bgf::Board<char>& sim_board) const {

    const char opp = opponent_symbol();
    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };
    const int rows = sim_board.get_rows();
    const int cols = sim_board.get_columns();

    int score = 0;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            for (int d = 0; d < 4; d++) {

                int er = r + 3 * dr[d];
                int ec = c + 3 * dc[d];

                if (!sim_board.in_bounds(er, ec))
                    continue;

                int mine = 0;
                int theirs = 0;

                for (int k = 0; k < 4; k++) {

                    char cell = sim_board.get_cell(r + k * dr[d], c + k * dc[d]);

                    if (cell == this->symbol)
                        mine++;
                    else if (cell == opp)
                        theirs++;
                }

                if (mine > 0 && theirs > 0)
                    continue;

                if (mine == 3) score += 5;
                else if (mine == 2) score += 2;

                if (theirs == 3) score -= 5;
                else if (theirs == 2) score -= 2;
            }
        }
    }

    // Center column is valuable in Connect Four
    for (int r = 0; r < rows; r++) {

        char cell = sim_board.get_cell(r, cols / 2);

        if (cell == this->symbol) score += 3;
        else if (cell == opp) score -= 3;
    }

    return score;
}

int FourInRowMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth,
    int alpha, int beta, bool is_maximizing) const {

    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return WIN_SCORE - depth;
    if (sim_board.is_win(opp_probe)) return depth - WIN_SCORE;

    if (sim_board.get_n_moves() == sim_board.get_rows() * sim_board.get_columns())
        return 0;

    if (depth == MAX_DEPTH)
        return evaluate(sim_board);

    if (is_maximizing) {

        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {

            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, alpha, beta, false));
            sim_board.undo_move(move);

            alpha = std::max(alpha, best_score);
            if (beta <= alpha)
                break;
        }

        return best_score;
    }
    else {

        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {

            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, alpha, beta, true));
            sim_board.undo_move(move);

            beta = std::min(beta, best_score);
            if (beta <= alpha)
                break;
        }

        return best_score;
    }
}

std::optional<bgf::Move<char>> FourInRowMinimaxPlayer::choose_move() {

    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {

        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, alpha, beta, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }

        alpha = std::max(alpha, best_score);
    }

    return best_move;
}

FourInRowUI::FourInRowUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourInRowUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {

        std::string name;

        std::cout << "Enter Player " << i + 1 << " name: ";
        std::getline(std::cin >> std::ws, name);

        char symbol = (i == 0) ? 'X' : 'O';

        std::cout << "\nPlayer " << i + 1 << " uses " << symbol << "\n";

        std::cout << "Choose player type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n";
        std::cout << "3. Smart AI\n";
        std::cout << "> ";

        int choice;

        while (!(std::cin >> choice) || choice < 1 || choice > 3) {

            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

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
            players[i] = std::make_shared<FourInRowMinimaxPlayer>(
                name, symbol
            );
        }
    }

    return players;
}

std::optional<bgf::Move<char>>
FourInRowUI::get_human_move(const bgf::Player<char>& player) {

    int col;
    const bgf::Board<char>* board = player.get_board_ptr();

    std::cout << "\n" << player.get_name()
        << " (" << player.get_symbol() << ") turn\n";
    std::cout << "Choose a column (0-6): ";

    while (true) {

        if (!(std::cin >> col)) {

            if (std::cin.eof())
                std::exit(0);

            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Choose a column (0-6): ";
            continue;
        }

        if (col < 0 || col > 6) {
            std::cout << "Column must be between 0 and 6: ";
            continue;
        }

        // Top row filled means the column is full
        if (board && board->get_cell(0, col) != ' ') {
            std::cout << "Column " << col << " is full. Choose another: ";
            continue;
        }

        break;
    }

    return bgf::Move<char>(0, col, player.get_symbol());
}