#include "FiveByFive_TicTacToe.h"
#include <iostream>
#include <limits>
#include <algorithm>

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, '.') {}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    char s = move.get_symbol();
    if (!in_bounds(r, c) || board[r][c] != '.' || (s != 'X' && s != 'O'))
        return false;
    board[r][c] = s;
    ++n_moves;
    return true;
}

int FiveByFiveBoard::count_sequences(char s) const {
    const int dr[] = {0, 1, 1, 1};
    const int dc[] = {1, 0, 1, -1};
    int total = 0;
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            for (int d = 0; d < 4; ++d) {
                int er = r + 2 * dr[d], ec = c + 2 * dc[d];
                if (!in_bounds(er, ec)) continue;
                if (board[r][c] == s && board[r + dr[d]][c + dc[d]] == s &&
                    board[er][ec] == s) ++total;
            }
        }
    }
    return total;
}

int FiveByFiveBoard::score(char s) const { return count_sequences(s); }

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char s = player.get_symbol();
    char other = (s == 'X') ? 'O' : 'X';
    return count_sequences(s) > count_sequences(other);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char s = player.get_symbol();
    char other = (s == 'X') ? 'O' : 'X';
    return count_sequences(s) < count_sequences(other);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves >= 24 && count_sequences('X') == count_sequences('O');
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char s) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24) return moves;
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c)
            if (board[r][c] == '.') moves.emplace_back(r, c, s);
    return moves;
}

FiveByFiveSmartPlayer::FiveByFiveSmartPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> FiveByFiveSmartPlayer::choose_move() {
    auto b = dynamic_cast<const FiveByFiveBoard*>(this->get_board_ptr());
    if (!b) return std::nullopt;
    auto moves = b->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    int bestValue = -100000;
    std::optional<bgf::Move<char>> best;
    char opponent = (this->symbol == 'X') ? 'O' : 'X';

    for (const auto& m : moves) {
        auto matrix = b->get_board_matrix();
        int r = m.get_x(), c = m.get_y();
        int own = 0, opp = 0;
        const int dr[] = {0, 1, 1, 1};
        const int dc[] = {1, 0, 1, -1};
        for (int d = 0; d < 4; ++d) {
            for (int start = -2; start <= 0; ++start) {
                int ownCount = 0, oppCount = 0;
                bool valid = true;
                for (int k = 0; k < 3; ++k) {
                    int rr = r + (start + k) * dr[d];
                    int cc = c + (start + k) * dc[d];
                    if (rr < 0 || rr >= 5 || cc < 0 || cc >= 5) { valid = false; break; }
                    char cell = (rr == r && cc == c) ? this->symbol : matrix[rr][cc];
                    if (cell == this->symbol) ++ownCount;
                    if (cell == opponent) ++oppCount;
                }
                if (valid) {
                    if (oppCount == 0) own += ownCount * ownCount;
                    if (ownCount == 0) opp += oppCount * oppCount;
                }
            }
        }
        int centerBonus = 4 - (std::abs(2 - r) + std::abs(2 - c));
        int value = own * 3 - opp * 2 + centerBonus;
        if (value > bestValue) {
            bestValue = value;
            best = m;
        }
    }
    return best;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    for (int i = 0; i < 2; ++i) {
        char symbol = (i == 0) ? 'X' : 'O';
        std::string name = prompt_player_name(i == 0 ? "Player 1" : "Player 2");
        bgf::PlayerType type = prompt_player_type(name);
        if (type == bgf::PlayerType::HUMAN)
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, type);
        else if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        else
            players[i] = std::make_shared<FiveByFiveSmartPlayer>(name, symbol);
    }
    return players;
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") enter row and column (0-4): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}

void run_five_by_five_game() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
