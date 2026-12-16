#include "Numerical_Tic_Tac_Toe.h"
#include <iostream>
#include <limits>
#include <string>


NumBoard::NumBoard() : bgf::Board<int>(3, 3, 0) {}

bool NumBoard::same15(int a, int b, int c) const {
    return a != 0 && b != 0 && c != 0 && a + b + c == 15;
}

bool NumBoard::update_board(const bgf::Move<int>& m) {
    int r = m.get_x();
    int c = m.get_y();
    int val = m.get_symbol();

    if (!in_bounds(r, c) || val < 1 || val > 9) return false;
    if (board[r][c] != 0 || used[val]) return false;

    if (n_moves % 2 == 0 && val % 2 == 0) return false;
    if (n_moves % 2 == 1 && val % 2 == 1) return false;

    board[r][c] = val;
    used[val] = true;
    move_history.push_back(val);
    last_move_player = (val % 2 == 1) ? 1 : 2;
    n_moves++;
    return true;
}

bool NumBoard::undo_move(const bgf::Move<int>& m) {
    int r = m.get_x();
    int c = m.get_y();
    int val = m.get_symbol();
    if (!in_bounds(r, c) || board[r][c] != val || move_history.empty())
        return false;

    board[r][c] = 0;
    used[val] = false;
    move_history.pop_back();
    n_moves--;
    if (move_history.empty())
        last_move_player = 0;
    else {
        int previous = move_history.back();
        last_move_player = (previous % 2 == 1) ? 1 : 2;
    }
    return true;
}

bool NumBoard::is_win(const bgf::Player<int>& player) const {
    if (last_move_player != player.get_symbol())
        return false;

    for (int i = 0; i < 3; i++) {
        if (same15(board[i][0], board[i][1], board[i][2])) return true;
        if (same15(board[0][i], board[1][i], board[2][i])) return true;
    }
    return same15(board[0][0], board[1][1], board[2][2]) ||
        same15(board[0][2], board[1][1], board[2][0]);
}

bool NumBoard::is_draw(const bgf::Player<int>& p) const {
    return !is_win(p) && n_moves == 9;
}

std::vector<bgf::Move<int>> NumBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    bool odd_turn = (n_moves % 2 == 0);
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (board[r][c] != 0) continue;
            for (int val = 1; val <= 9; ++val) {
                if (used[val]) continue;
                if ((odd_turn && val % 2 == 0) || (!odd_turn && val % 2 == 1)) continue;
                if ((symbol == 1 && val % 2 != 1) || (symbol == 2 && val % 2 != 0)) continue;
                moves.emplace_back(r, c, val);
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<int>> NumBoard::clone() const {
    return std::make_unique<NumBoard>(*this);
}

NumericalSmartPlayer::NumericalSmartPlayer(std::string name, int symbol)
    : bgf::Player<int>(std::move(name), symbol, bgf::PlayerType::AI) {}

int NumericalSmartPlayer::minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<int> self_probe("AI", this->symbol, bgf::PlayerType::AI);
    int opponent_symbol = (this->symbol == 1) ? 2 : 1;
    bgf::Player<int> opp_probe("Opponent", opponent_symbol, bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 100 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 100;
    if (sim_board.is_draw(self_probe) || depth >= 5)
        return 0;

    int symbol = is_maximizing ? this->symbol : opponent_symbol;
    auto moves = sim_board.get_valid_moves(symbol);
    if (moves.empty()) return 0;

    int best = is_maximizing ? std::numeric_limits<int>::min()
                             : std::numeric_limits<int>::max();
    for (const auto& move : moves) {
        if (!sim_board.update_board(move)) continue;
        int score = minimax(sim_board, depth + 1, !is_maximizing);
        sim_board.undo_move(move);
        best = is_maximizing ? std::max(best, score) : std::min(best, score);
    }
    return best;
}

std::optional<bgf::Move<int>> NumericalSmartPlayer::choose_move() {
    const bgf::Board<int>* board = get_board_ptr();
    if (!board) return std::nullopt;

    auto sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    auto moves = sim_board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    bgf::Player<int> self_probe("AI", this->symbol, bgf::PlayerType::AI);
    for (const auto& move : moves) {
        if (!sim_board->update_board(move)) continue;
        bool wins = sim_board->is_win(self_probe);
        sim_board->undo_move(move);
        if (wins) return move;
    }

    int opponent_symbol = (this->symbol == 1) ? 2 : 1;
    bgf::Player<int> opp_probe("Opponent", opponent_symbol, bgf::PlayerType::HUMAN);
    for (const auto& opp_move : sim_board->get_valid_moves(opponent_symbol)) {
        if (!sim_board->update_board(opp_move)) continue;
        bool opp_wins = sim_board->is_win(opp_probe);
        sim_board->undo_move(opp_move);
        if (opp_wins) {
            for (const auto& own_move : moves) {
                if (own_move.get_x() == opp_move.get_x() &&
                    own_move.get_y() == opp_move.get_y())
                    return own_move;
            }
        }
    }

    int best = std::numeric_limits<int>::min();
    std::optional<bgf::Move<int>> best_move;
    for (const auto& move : moves) {
        if (!sim_board->update_board(move)) continue;
        int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(move);
        if (score > best) {
            best = score;
            best_move = move;
        }
    }
    return best_move;
}


NumUI::NumUI() : bgf::ConsoleUI<int>(3) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol)
        -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<NumericalSmartPlayer>(name, symbol);
        return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1 (odd numbers)", 1),
        create_player("Player 2 (even numbers)", 2)
    };
}

std::optional<bgf::Move<int>> NumUI::get_human_move(const bgf::Player<int>& p) {
    int r, c, val;
    const char* allowed = (p.get_symbol() == 1) ? "odd" : "even";
    std::cout << p.get_name() << " (" << allowed
              << " numbers) - enter row column number (0-2 0-2 1-9): ";

    while (!(std::cin >> r >> c >> val) ||
           r < 0 || r > 2 || c < 0 || c > 2 ||
           val < 1 || val > 9 ||
           ((p.get_symbol() == 1) ? (val % 2 == 0) : (val % 2 != 0))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row, column, and an "
                  << allowed << " number: ";
    }

    return bgf::Move<int>(r, c, val);
}