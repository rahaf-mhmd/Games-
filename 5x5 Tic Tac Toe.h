#pragma once

#include "BoardGame_Framework.h"
#include <vector>

class FiveByFiveBoard : public bgf::Board<char> {
private:
    int count_sequences(char symbol) const;

public:
    FiveByFiveBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    int score(char symbol) const;
};

class FiveByFiveSmartPlayer : public bgf::Player<char> {
public:
    FiveByFiveSmartPlayer(const std::string& name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FiveByFiveConsoleUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

void run_five_by_five_game();
