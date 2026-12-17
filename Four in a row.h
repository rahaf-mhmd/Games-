#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class FourInRowBoard : public bgf::Board<char> {

private:
    static constexpr int ROWS = 6;
    static constexpr int COLS = 7;
    static constexpr char BLANK = ' ';

    // Find the lowest available row in a column
    int get_available_row(int col) const;

    // Check four connected marks
    bool check_four(int row, int col, char symbol) const;

public:
    FourInRowBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourInRowMinimaxPlayer : public bgf::Player<char> {

private:
    static constexpr int MAX_DEPTH = 6;
    static constexpr int WIN_SCORE = 100000;

    char opponent_symbol() const;
    int evaluate(const bgf::Board<char>& sim_board) const;
    int minimax(bgf::Board<char>& sim_board, int depth,
        int alpha, int beta, bool is_maximizing) const;

public:
    FourInRowMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class FourInRowUI : public bgf::ConsoleUI<char> {

public:
    FourInRowUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};