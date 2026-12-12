#include "TicTacToe4x4.h"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>

Board4x4::Board4x4() : bgf::Board<char>(4, 4, ' ') {
    board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';
    board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
}

bool Board4x4::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int to_x = move.get_x();
    int to_y = move.get_y();
    int from_x = *move.get_from_x();
    int from_y = *move.get_from_y();
    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) {
        return false;
    }

    if (board[from_x][from_y] != sym || board[to_x][to_y] != ' ') {
        return false;
    }

    int diff_x = std::abs(to_x - from_x);
    int diff_y = std::abs(to_y - from_y);
    if (diff_x + diff_y != 1) {
        return false;
    }

    board[from_x][from_y] = ' ';
    board[to_x][to_y] = sym;
    n_moves++;

    return true;
}

bool Board4x4::is_win(const bgf::Player<char>& player) const {
    char c = player.get_symbol();

    for (int r = 0; r < 4; r++) {
        for (int col = 0; col <= 1; col++) {
            if (board[r][col] == c && board[r][col + 1] == c && board[r][col + 2] == c) {
                return true;
            }
        }
    }

    for (int col = 0; col < 4; col++) {
        for (int r = 0; r <= 1; r++) {
            if (board[r][col] == c && board[r + 1][col] == c && board[r + 2][col] == c) {
                return true;
            }
        }
    }

    for (int r = 0; r <= 1; r++) {
        for (int col = 0; col <= 1; col++) {
            if (board[r][col] == c && board[r + 1][col + 1] == c && board[r + 2][col + 2] == c) {
                return true;
            }
        }
    }

    for (int r = 0; r <= 1; r++) {
        for (int col = 2; col <= 3; col++) {
            if (board[r][col] == c && board[r + 1][col - 1] == c && board[r + 2][col - 2] == c) {
                return true;
            }
        }
    }

    return false;
}

bool Board4x4::is_draw(const bgf::Player<char>& player) const {
    if (n_moves >= 100) return true;
    return get_valid_moves(player.get_symbol()).empty();
}

std::unique_ptr<bgf::Board<char>> Board4x4::clone() const {
    return std::make_unique<Board4x4>(*this);
}

std::vector<bgf::Move<char>> Board4x4::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (board[r][c] == symbol) {
                if (in_bounds(r - 1, c) && board[r - 1][c] == ' ')
                    moves.push_back(bgf::Move<char>(r - 1, c, symbol, r, c));

                if (in_bounds(r + 1, c) && board[r + 1][c] == ' ')
                    moves.push_back(bgf::Move<char>(r + 1, c, symbol, r, c));

                if (in_bounds(r, c - 1) && board[r][c - 1] == ' ')
                    moves.push_back(bgf::Move<char>(r, c - 1, symbol, r, c));

                if (in_bounds(r, c + 1) && board[r][c + 1] == ' ')
                    moves.push_back(bgf::Move<char>(r, c + 1, symbol, r, c));
            }
        }
    }
    return moves;
}


SmartPlayer4x4::SmartPlayer4x4(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> SmartPlayer4x4::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::vector<bgf::Move<char>> my_moves = board->get_valid_moves(symbol);
    if (my_moves.empty()) return std::nullopt;

    for (int i = 0; i < my_moves.size(); i++) {
        auto copy_board = board->clone();
        copy_board->update_board(my_moves[i]);
        if (copy_board->is_win(*this)) {
            return my_moves[i];
        }
    }

    char opp_sym = (symbol == 'X') ? 'O' : 'X';
    bgf::Player<char> opp_player("Opponent", opp_sym, bgf::PlayerType::HUMAN);
    std::vector<bgf::Move<char>> opp_moves = board->get_valid_moves(opp_sym);

    for (int i = 0; i < opp_moves.size(); i++) {
        auto copy_board = board->clone();
        copy_board->update_board(opp_moves[i]);
        if (copy_board->is_win(opp_player)) {
            int danger_x = opp_moves[i].get_x();
            int danger_y = opp_moves[i].get_y();

            for (int j = 0; j < my_moves.size(); j++) {
                if (my_moves[j].get_x() == danger_x && my_moves[j].get_y() == danger_y) {
                    return my_moves[j];
                }
            }
        }
    }

    int random_index = std::rand() % my_moves.size();
    return my_moves[random_index];
}


ConsoleUI4x4::ConsoleUI4x4() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> ConsoleUI4x4::setup_players() {
    std::string name1 = prompt_player_name("Player X");
    bgf::PlayerType type1 = prompt_player_type("Player X");

    std::shared_ptr<bgf::Player<char>> p1;
    if (type1 == bgf::PlayerType::HUMAN)
        p1 = std::make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
    else if (type1 == bgf::PlayerType::AI)
        p1 = std::make_shared<SmartPlayer4x4>(name1, 'X');
    else
        p1 = std::make_shared<bgf::RandomPlayer<char>>(name1, 'X');

    std::string name2 = prompt_player_name("Player O");
    bgf::PlayerType type2 = prompt_player_type("Player O");

    std::shared_ptr<bgf::Player<char>> p2;
    if (type2 == bgf::PlayerType::HUMAN)
        p2 = std::make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
    else if (type2 == bgf::PlayerType::AI)
        p2 = std::make_shared<SmartPlayer4x4>(name2, 'O');
    else
        p2 = std::make_shared<bgf::RandomPlayer<char>>(name2, 'O');

    return { p1, p2 };
}

std::optional<bgf::Move<char>> ConsoleUI4x4::get_human_move(const bgf::Player<char>& player) {
    int from_x, from_y, to_x, to_y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")\n";
    std::cout << "Enter from_row from_col to_row to_col (0 to 3): ";

    while (!(std::cin >> from_x >> from_y >> to_x >> to_y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter 4 numbers: ";
    }

    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}