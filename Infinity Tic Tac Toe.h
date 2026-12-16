#pragma once

#include "BoardGame_Framework.h"
#include <deque>
#include <tuple>
#include <vector>

class InfinityBoard : public bgf::Board<char> {
private:
    std::deque<std::pair<int, int>> move_history;
    std::vector<std::tuple<int, int, char>> removal_history;
    int last_row = -1;
    int last_col = -1;
    bool has_three(char symbol) const;

public:
    InfinityBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class InfinityRandomPlayer : public bgf::Player<char> {
public:
    InfinityRandomPlayer(const std::string& name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class InfinitySmartPlayer : public bgf::Player<char> {
public:
    InfinitySmartPlayer(const std::string& name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class InfinityConsoleUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

void run_infinity_tictactoe();
