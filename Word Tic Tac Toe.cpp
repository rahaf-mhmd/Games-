#include "Word Tic Tac Toe.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <random>
#include <limits>
#include <cctype>

WordBoard::WordBoard() : bgf::Board<char>(3, 3, '.') {
    if (!load_dictionary("dic.txt")) {
        load_dictionary("Dic.txt");
    }
    if (dictionary.empty()) {
        const char* fallback[] = {"CAT","DOG","SUN","BAT","CAR","MAP","PEN","TOP","HAT","CUP","BED","RED","BOX","FOX","RUN","FUN","WIN","YES","NOT","ONE","TWO","SIT","BIG","HOT","COT","MAT","RAT","FAN","MAN","CAN","PAN","TAN","PIN","FIN","BIN","TIN","HEN","TEN","DEN","MEN","LOW","ROW","HOW","NOW","COW","TOY","BOY","JOY","KEY","SKY","TRY","CRY","FLY","PLY","USE","ACE","AGE","AIR","ALL","AND","ANT","ANY","APE","ARE","ARM","ART","ASK","ATE","BAD","BAG","BAN","BAR","BAY","BEE","BET","BIT","BOW","BUS","BUT","BUY","DAY","DID","DIG","EAR","EAT","END","EYE","FAR","FAT","FIT","GET","GOD","GOT","GUY","HER","HIM","HIS","HIT","ILL","INK","ITS","JOB","LET","LIE","LIP","LOT","MAD","MIX","MOM","MUD","MUG","NET","NEW","NOD","NOR","OAK","OAR","ODD","OFF","OLD","OUR","OUT","OWN","PAY","PEA","PET","PIE","PIG","POT","PUT","RAW","RAY","RID","RIP","ROB","ROT","SAD","SAT","SAW","SEA","SEE","SET","SHE","SHY","SIR","SIX","SKI","SON","SOW","SPA","SPY","STY","SUM","TAP","TAR","TEA","THE","THO","TIE","TIP","TOE","TOO","VAN","VAT","VET","VIA","WAR","WAY","WEB","WET","WHO","WHY","WIN","WIT","WON","YAM","YAP","YET","YOU","ZIP"};
        for (const char* w : fallback) dictionary.insert(w);
    }
}

bool WordBoard::load_dictionary(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) return false;
    std::string word;
    while (file >> word) {
        std::string clean;
        for (unsigned char ch : word)
            if (std::isalpha(ch)) clean.push_back(static_cast<char>(std::toupper(ch)));
        if (clean.size() == 3) dictionary.insert(clean);
    }
    return !dictionary.empty();
}

bool WordBoard::is_word(const std::string& word) const {
    return dictionary.find(word) != dictionary.end();
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    char letter = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));
    if (!in_bounds(r, c) || board[r][c] != '.' || !std::isalpha(static_cast<unsigned char>(letter)))
        return false;
    board[r][c] = letter;
    last_row = r;
    last_col = c;
    ++n_moves;
    return true;
}

bool WordBoard::has_word_through(int row, int col) const {
    if (!in_bounds(row, col) || board[row][col] == '.') return false;
    const int dr[] = {0, 1, 1, 1};
    const int dc[] = {1, 0, 1, -1};
    for (int d = 0; d < 4; ++d) {
        for (int offset = -2; offset <= 0; ++offset) {
            std::string word;
            bool valid = true;
            bool includesLast = false;
            for (int k = 0; k < 3; ++k) {
                int r = row + (offset + k) * dr[d];
                int c = col + (offset + k) * dc[d];
                if (!in_bounds(r, c) || board[r][c] == '.') { valid = false; break; }
                if (r == row && c == col) includesLast = true;
                word.push_back(board[r][c]);
            }
            if (valid && includesLast && is_word(word)) return true;
        }
    }
    return false;
}

bool WordBoard::is_win(const bgf::Player<char>&) const {
    return last_row >= 0 && has_word_through(last_row, last_col);
}

bool WordBoard::is_draw(const bgf::Player<char>&) const { return n_moves >= 9; }

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (board[r][c] == '.') moves.emplace_back(r, c, 'A');
    return moves;
}

const std::set<std::string>& WordBoard::get_dictionary() const { return dictionary; }

WordRandomPlayer::WordRandomPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::RANDOM) {}

std::optional<bgf::Move<char>> WordRandomPlayer::choose_move() {
    auto b = dynamic_cast<const WordBoard*>(this->get_board_ptr());
    if (!b) return std::nullopt;
    std::vector<std::pair<int,int>> empty;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (b->get_cell(r,c) == '.') empty.push_back({r,c});
    if (empty.empty()) return std::nullopt;
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> pos(0, static_cast<int>(empty.size()) - 1);
    std::uniform_int_distribution<int> letter(0, 25);
    auto p = empty[pos(rng)];
    return bgf::Move<char>(p.first, p.second, static_cast<char>('A' + letter(rng)));
}

WordSmartPlayer::WordSmartPlayer(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

std::optional<bgf::Move<char>> WordSmartPlayer::choose_move() {
    auto b = dynamic_cast<const WordBoard*>(this->get_board_ptr());
    if (!b) return std::nullopt;
    const auto& dict = b->get_dictionary();
    const auto& matrix = b->get_board_matrix();
    int bestScore = -1;
    std::optional<bgf::Move<char>> best;

    // Prefer a move that completes a valid word immediately.
    for (const auto& word : dict) {
        for (int d = 0; d < 4; ++d) {
            const int dr[] = {0,1,1,1};
            const int dc[] = {1,0,1,-1};
            for (int r = 0; r < 3; ++r) for (int c = 0; c < 3; ++c) {
                int er = r + 2*dr[d], ec = c + 2*dc[d];
                if (er < 0 || er >= 3 || ec < 0 || ec >= 3) continue;
                int blanks = 0, br = -1, bc = -1, blankIndex = -1;
                bool match = true;
                for (int k = 0; k < 3; ++k) {
                    int rr = r + k*dr[d], cc = c + k*dc[d];
                    if (matrix[rr][cc] == '.') { ++blanks; br = rr; bc = cc; blankIndex = k; }
                    else if (matrix[rr][cc] != word[k]) { match = false; break; }
                }
                if (match && blanks == 1) return bgf::Move<char>(br, bc, word[static_cast<std::size_t>(blankIndex)]);
            }
        }
    }

    // Otherwise choose an empty square and a letter that leaves the largest number of dictionary patterns possible.
    for (int r = 0; r < 3; ++r) for (int c = 0; c < 3; ++c) {
        if (matrix[r][c] != '.') continue;
        for (char letter = 'A'; letter <= 'Z'; ++letter) {
            int score = 0;
            for (const auto& word : dict) {
                if (word[0] != letter && word[1] != letter && word[2] != letter) continue;
                for (int d = 0; d < 4; ++d) {
                    const int dr[] = {0,1,1,1};
                    const int dc[] = {1,0,1,-1};
                    for (int offset = -2; offset <= 0; ++offset) {
                        int sr = r + offset*dr[d], sc = c + offset*dc[d];
                        int er = sr + 2*dr[d], ec = sc + 2*dc[d];
                        if (sr < 0 || sr >= 3 || sc < 0 || sc >= 3 || er < 0 || er >= 3 || ec < 0 || ec >= 3) continue;
                        bool ok = true;
                        for (int k = 0; k < 3; ++k) {
                            int rr = sr+k*dr[d], cc = sc+k*dc[d];
                            char existing = (rr == r && cc == c) ? letter : matrix[rr][cc];
                            if (existing != '.' && existing != word[k]) { ok = false; break; }
                        }
                        if (ok) ++score;
                    }
                }
            }
            if (score > bestScore) {
                bestScore = score;
                best = bgf::Move<char>(r, c, letter);
            }
        }
    }
    return best;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    for (int i = 0; i < 2; ++i) {
        char symbol = (i == 0) ? 'X' : 'O';
        std::string name = prompt_player_name(i == 0 ? "Player 1" : "Player 2");
        bgf::PlayerType type = prompt_player_type(name);
        if (type == bgf::PlayerType::HUMAN)
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, type);
        else if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<WordRandomPlayer>(name, symbol);
        else
            players[i] = std::make_shared<WordSmartPlayer>(name, symbol);
    }
    return players;
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    char letter;
    std::cout << player.get_name() << " - enter row, column (0-2) and letter: ";
    if (!(std::cin >> r >> c >> letter)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    return bgf::Move<char>(r, c, letter);
}

void run_word_tictactoe() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
