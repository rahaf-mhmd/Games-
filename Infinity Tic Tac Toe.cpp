#include "Infinity Tic Tac Toe.h"
#include <iostream>
#include <limits>
#include <random>
#include <algorithm>

InfinityBoard::InfinityBoard() : bgf::Board<char>(3, 3, '.') {}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char s = move.get_symbol();
    if (!in_bounds(r, c) || board[r][c] != '.' || (s != 'X' && s != 'O'))
        return false;

    board[r][c] = s;
    move_history.push_back({r, c});
    ++n_moves;

    if (move_history.size() > 6) {
        auto oldest = move_history.front();
        move_history.pop_front();
        char removed_symbol = board[oldest.first][oldest.second];
        board[oldest.first][oldest.second] = '.';
        removal_history.emplace_back(oldest.first, oldest.second, removed_symbol);
    }

    last_row = r;
    last_col = c;
    return true;
}

bool InfinityBoard::has_three(char s) const {
    const int dr[] = {0, 1, 1, 1};
    const int dc[] = {1, 0, 1, -1};
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (board[r][c] != s) continue;
            for (int d = 0; d < 4; ++d) {
                int er = r + 2 * dr[d];
                int ec = c + 2 * dc[d];
                if (in_bounds(er, ec) &&
                    board[r + dr[d]][c + dc[d]] == s && board[er][ec] == s)
                    return true;
            }
        }
    }
    return false;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool InfinityBoard::is_draw(const bgf::Player<char>&) const {
    return false;
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char s) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (board[r][c] == '.') moves.emplace_back(r, c, s);
    return moves;
}

bool InfinityBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char s = move.get_symbol();
    if (!in_bounds(r, c) || board[r][c] != s || move_history.empty())
        return false;

    if (!removal_history.empty()) {
        auto [removed_r, removed_c, removed_symbol] = removal_history.back();
        removal_history.pop_back();
        board[removed_r][removed_c] = removed_symbol;
        move_history.push_front({removed_r, removed_c});
    }

    board[r][c] = '.';
    move_history.pop_back();
    n_moves--;
    if (move_history.empty()) {
        last_row = -1;
        last_col = -1;
    } else {
        last_row = move_history.back().first;
        last_col = move_history.back().second;
    }
    return true;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

InfinityRandomPlayer::InfinityRandomPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::RANDOM) {}

std::optional<bgf::Move<char>> InfinityRandomPlayer::choose_move() {
    auto b = dynamic_cast<const InfinityBoard*>(this->get_board_ptr());
    if (!b) return std::nullopt;
    auto moves = b->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<std::size_t> pick(0, moves.size() - 1);
    return moves[pick(rng)];
}

InfinitySmartPlayer::InfinitySmartPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> InfinitySmartPlayer::choose_move() {
    auto b = dynamic_cast<const InfinityBoard*>(this->get_board_ptr());
    if (!b) return std::nullopt;
    auto moves = b->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    auto sim_board = b->clone();
    bgf::Player<char> self_probe("AI", this->symbol, bgf::PlayerType::AI);
    for (const auto& move : moves) {
        if (!sim_board->update_board(move)) continue;
        bool wins = sim_board->is_win(self_probe);
        sim_board->undo_move(move);
        if (wins) return move;
    }

    char opponent = (this->symbol == 'X') ? 'O' : 'X';
    bgf::Player<char> opp_probe("Opponent", opponent, bgf::PlayerType::HUMAN);
    for (const auto& opp_move : sim_board->get_valid_moves(opponent)) {
        if (!sim_board->update_board(opp_move)) continue;
        bool wins = sim_board->is_win(opp_probe);
        sim_board->undo_move(opp_move);
        if (wins) {
            for (const auto& move : moves) {
                if (move.get_x() == opp_move.get_x() &&
                    move.get_y() == opp_move.get_y())
                    return move;
            }
        }
    }

    const auto& matrix = b->get_board_matrix();
    int bestScore = -100000;
    std::optional<bgf::Move<char>> best;
    const int dr[] = {0, 1, 1, 1};
    const int dc[] = {1, 0, 1, -1};

    for (const auto& move : moves) {
        int r = move.get_x(), c = move.get_y();
        int score = 0;
        for (int d = 0; d < 4; ++d) {
            int own = 0, opp = 0;
            for (int k = -2; k <= 2; ++k) {
                int rr = r + k * dr[d], cc = c + k * dc[d];
                if (rr < 0 || rr >= 3 || cc < 0 || cc >= 3) continue;
                char cell = (rr == r && cc == c) ? this->symbol : matrix[rr][cc];
                if (cell == this->symbol) ++own;
                if (cell == opponent) ++opp;
            }
            score += own * own * 3 + opp * opp * 2;
        }
        if (r == 1 && c == 1) score += 3;
        if (score > bestScore) {
            bestScore = score;
            best = move;
        }
    }
    return best;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    for (int i = 0; i < 2; ++i) {
        char symbol = (i == 0) ? 'X' : 'O';
        std::string name = prompt_player_name(i == 0 ? "Player 1" : "Player 2");
        bgf::PlayerType type = prompt_player_type(name);
        if (type == bgf::PlayerType::HUMAN)
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, type);
        else if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<InfinityRandomPlayer>(name, symbol);
        else
            players[i] = std::make_shared<InfinitySmartPlayer>(name, symbol);
    }
    return players;
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " - enter row and column (0-2): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}

void run_infinity_tictactoe() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
