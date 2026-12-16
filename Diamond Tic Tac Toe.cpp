#include "Diamond Tic Tac Toe.h"
#include <algorithm>
#include <iostream>
#include <limits>


DiamondBoard::DiamondBoard()
    : bgf::Board<char>(7, 7, BLANK) 
    {
        // Mark cells outside the playable diamond.
        for(int i{ 0 }; i < rows; ++i)
        {
            for(int j{ 0 }; j < columns; ++j)
            {
                int r{ (i > 3) ? i - 3 : 3 - i }; 
                int c{ (j > 3) ? j - 3 : 3 - j }; 

                if( r + c > 3 )
                    board[i][j] = '#'; 
            }
        }
    }

bool DiamondBoard::update_board(const bgf::Move<char>& move) 
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) 
    {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) 
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) 
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const 
{
    char s = player.get_symbol();

    // The shortest qualifying combination uses six marks when the lines intersect.
    if (n_moves < 6)
        return false;

    int counter{ 0 }; 
    for(int i{ 0 }; i < rows; ++i)
    {
        for(int j{ 0 }; j < columns; ++j)
        {
            if(board[i][j] == s)
                counter += 1; 
        }
    }
    if(counter > 5)
    {
        // Direction indexes correspond to horizontal, vertical, and both diagonals.
        int row_change[4] = { 0, 1, 1, 1 };
        int col_change[4] = { 1, 0, 1, -1 };

        // Record whether each direction contains a line of the required length.
        bool has_three[4] = { false, false, false, false };
        bool has_four[4] = { false, false, false, false };

        for (int i{ 0 }; i < rows; ++i)
        {
            for (int j{ 0 }; j < columns; ++j)
            {
                for (int direction{ 0 }; direction < 4; ++direction)
                {
                    // Check whether a line starts at this cell in the current direction.
                    bool three_matches = true;

                    for (int k{ 0 }; k < 3; ++k)
                    {
                        int row = i + k * row_change[direction];
                        int col = j + k * col_change[direction];

                        if (row < 0 || row >= rows ||
                            col < 0 || col >= columns ||
                            board[row][col] != s)
                        {
                            three_matches = false;
                            break;
                        }
                    }

                    if (three_matches)
                        has_three[direction] = true;

                    // A separate scan allows the three- and four-mark lines to overlap.
                    bool four_matches = true;

                    for (int k{ 0 }; k < 4; ++k)
                    {
                        int row = i + k * row_change[direction];
                        int col = j + k * col_change[direction];

                        if (row < 0 || row >= rows ||
                            col < 0 || col >= columns ||
                            board[row][col] != s)
                        {
                            four_matches = false;
                            break;
                        }
                    }

                    if (four_matches)
                        has_four[direction] = true;
                }
            }
        }

        // A win requires both line lengths in distinct directions.
        for (int three_direction{ 0 }; three_direction < 4; ++three_direction)
        {
            for (int four_direction{ 0 }; four_direction < 4; ++four_direction)
            {
                if (three_direction != four_direction &&
                    has_three[three_direction] &&
                    has_four[four_direction])
                {
                    return true;
                }
            }
        }
    }

    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const 
{
    int blank_cells = 0;
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
                ++blank_cells;
        }
    }

    char other_symbol = (player.get_symbol() == 'X') ? 'O' : 'X';
    bgf::Player<char> opponent_probe("Opponent", other_symbol, bgf::PlayerType::HUMAN);

    return blank_cells == 0 && !is_win(player) && !is_win(opponent_probe);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const 
{
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const 
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(50 - n_moves);

    for (int i = 0; i < rows; ++i) 
    {
        for (int j = 0; j < columns; ++j) 
        {
            if (board[i][j] == BLANK) 
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}


DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) 
    {
}

char DiamondMinimaxPlayer::opponent_symbol() const 
{
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const 
{
    constexpr int MAX_SEARCH_DEPTH = 3;
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    // Stop at terminal positions before applying the search depth limit.
    if (sim_board.is_win(self_probe)) return 50 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 50;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= MAX_SEARCH_DEPTH) return 0;

    if (is_maximizing) 
    {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) 
        {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else 
    {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) 
        {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}
 
std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() 
{
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    // Search a copy so evaluating moves does not change the live game.
    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    // Take an immediate winning move before considering other strategies.
    for (const auto& move : candidates)
    {
        if (!sim_board->update_board(move))
            continue;

        bool wins_now = sim_board->is_win(self_probe);
        sim_board->undo_move(move);

        if (wins_now)
            return move;
    }

    // Block the first cell where the opponent could win on their next move.
    std::vector<bgf::Move<char>> opponent_moves =
        sim_board->get_valid_moves(opponent_symbol());
    for (const auto& opponent_move : opponent_moves)
    {
        if (!sim_board->update_board(opponent_move))
            continue;

        bool opponent_wins = sim_board->is_win(opp_probe);
        sim_board->undo_move(opponent_move);

        if (opponent_wins)
        {
            for (const auto& move : candidates)
            {
                if (move.get_x() == opponent_move.get_x() &&
                    move.get_y() == opponent_move.get_y())
                {
                    return move;
                }
            }
        }
    }

    // Use the existing minimax search when no immediate win or block is available.
    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) 
    {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) 
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) 
    {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() 
{
    // Keep player creation consistent for both symbols and supported player types.
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> 
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) 
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return 
    {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) 
{
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 7 || y < 0 || y > 7) 
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

