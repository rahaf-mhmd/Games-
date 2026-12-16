#pragma once

#include "BoardGame_Framework.h"
#include <set>
#include <string>
#include <vector>

class WordBoard : public bgf::Board<char> {
private:
    std::set<std::string> dictionary;
    int last_row = -1;
    int last_col = -1;
    bool load_dictionary(const std::string& filename);
    bool is_word(const std::string& word) const;

public:
    WordBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool has_word_through(int row, int col) const;
    const std::set<std::string>& get_dictionary() const;
};

class WordRandomPlayer : public bgf::Player<char> {
public:
    WordRandomPlayer(const std::string& name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class WordSmartPlayer : public bgf::Player<char> {
public:
    WordSmartPlayer(const std::string& name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

void run_word_tictactoe();
