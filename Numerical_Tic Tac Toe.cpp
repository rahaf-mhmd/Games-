#include "BoardGame_Framework.h"
#include <array>
#include <iostream>
#include <memory>
#include <optional>
#include <string>

using namespace std;

class NumBoard : public bgf::Board<int> {
private:
    bool used[10]{};

    bool same15(int a, int b, int c) const {
        return a != 0 && b != 0 && c != 0 && a + b + c == 15;
    }

public:
    NumBoard() : bgf::Board<int>(3, 3, 0) {}

    bool update_board(const bgf::Move<int>& m) override {
        int r = m.get_x();
        int c = m.get_y();
        int val = m.get_symbol();

        if (!in_bounds(r, c) || val < 1 || val > 9) return false;
        if (board[r][c] != 0 || used[val]) return false;

        if (n_moves % 2 == 0 && val % 2 == 0) return false;
        if (n_moves % 2 == 1 && val % 2 == 1) return false;

        board[r][c] = val;
        used[val] = true;
        n_moves++;
        return true;
    }

    bool is_win(const bgf::Player<int>&) const override {
        for (int i = 0; i < 3; i++) {
            if (same15(board[i][0], board[i][1], board[i][2])) return true;
            if (same15(board[0][i], board[1][i], board[2][i])) return true;
        }
        return same15(board[0][0], board[1][1], board[2][2]) ||
            same15(board[0][2], board[1][1], board[2][0]);
    }

    bool is_draw(const bgf::Player<int>& p) const override {
        return !is_win(p) && n_moves == 9;
    }
};

class NumUI : public bgf::ConsoleUI<int> {
public:
    NumUI() : bgf::ConsoleUI<int>(3) {}

    array<shared_ptr<bgf::Player<int>>, 2> setup_players() override {
        string p1, p2;
        cout << "Player 1 name: ";
        cin >> p1;
        cout << "Player 2 name: ";
        cin >> p2;

        return {
            make_shared<bgf::Player<int>>(p1, 1, bgf::PlayerType::HUMAN),
            make_shared<bgf::Player<int>>(p2, 2, bgf::PlayerType::HUMAN)
        };
    }

    optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& p) override {
        int r, c, val;
        cout << p.get_name() << " (row col num): ";
        if (!(cin >> r >> c >> val)) {
            cin.clear();
            cin.ignore(1000, '\n');
            return nullopt;
        }
        return bgf::Move<int>(r, c, val);
    }
};

void start_numerical_game() {
    auto b = make_shared<NumBoard>();
    auto ui = make_shared<NumUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(b, players, ui);
    engine.run();
}


