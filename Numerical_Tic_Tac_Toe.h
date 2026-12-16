#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class NumBoard : public bgf::Board<int> {
private:
    bool used[10]{};
    int last_move_player = 0;
    std::vector<int> move_history;

    bool same15(int a, int b, int c) const;

public:
    NumBoard();

    bool update_board(const bgf::Move<int>& m) override;
    bool is_win(const bgf::Player<int>&) const override;
    bool is_draw(const bgf::Player<int>& p) const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
    bool undo_move(const bgf::Move<int>& m) override;
    std::unique_ptr<bgf::Board<int>> clone() const override;
};

class NumericalSmartPlayer : public bgf::Player<int> {
private:
    int minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing) const;

public:
    NumericalSmartPlayer(std::string name, int symbol);
    std::optional<bgf::Move<int>> choose_move() override;
};

class NumUI : public bgf::ConsoleUI<int> {
public:
    NumUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& p) override;
};