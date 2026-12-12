#include "Pyramid_XO.h"
#include <cstdlib>
#include <iostream>
#include <limits>

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, '#') {
    board[0][2] = ' ';

    board[1][1] = ' ';
    board[1][2] = ' ';
    board[1][3] = ' ';

    board[2][0] = ' ';
    board[2][1] = ' ';
    board[2][2] = ' ';
    board[2][3] = ' ';
    board[2][4] = ' ';
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = sym;
    n_moves++;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char c = player.get_symbol();

    if (board[0][2] == c && board[1][2] == c && board[2][2] == c) return true;

    if (board[0][2] == c && board[1][1] == c && board[2][0] == c) return true;
    if (board[0][2] == c && board[1][3] == c && board[2][4] == c) return true;

    if (board[1][1] == c && board[1][2] == c && board[1][3] == c) return true;

    if (board[2][0] == c && board[2][1] == c && board[2][2] == c) return true;
    if (board[2][1] == c && board[2][2] == c && board[2][3] == c) return true;
    if (board[2][2] == c && board[2][3] == c && board[2][4] == c) return true;

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9 && !is_win(player));
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 5; c++) {
            if (board[r][c] == ' ') {
                moves.push_back(bgf::Move<char>(r, c, symbol));
            }
        }
    }
    return moves;
}

SmartPlayerPyramid::SmartPlayerPyramid(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> SmartPlayerPyramid::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::vector<bgf::Move<char>> valid_moves = board->get_valid_moves(symbol);
    if (valid_moves.empty()) return std::nullopt;

    for (int i = 0; i < valid_moves.size(); i++) {
        auto copy_board = board->clone();
        copy_board->update_board(valid_moves[i]);
        if (copy_board->is_win(*this)) {
            return valid_moves[i];
        }
    }

    char opp_sym = (symbol == 'X') ? 'O' : 'X';
    bgf::Player<char> opp_player("Opponent", opp_sym, bgf::PlayerType::HUMAN);

    for (int i = 0; i < valid_moves.size(); i++) {
        bgf::Move<char> opp_test_move(valid_moves[i].get_x(), valid_moves[i].get_y(), opp_sym);
        auto copy_board = board->clone();
        copy_board->update_board(opp_test_move);
        if (copy_board->is_win(opp_player)) {
            return valid_moves[i];
        }
    }

    for (int i = 0; i < valid_moves.size(); i++) {
        if ((valid_moves[i].get_x() == 1 && valid_moves[i].get_y() == 2) ||
            (valid_moves[i].get_x() == 0 && valid_moves[i].get_y() == 2)) {
            return valid_moves[i];
        }
    }

    int random_index = std::rand() % valid_moves.size();
    return valid_moves[random_index];
}

PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    std::string name1 = prompt_player_name("Player X");
    bgf::PlayerType type1 = prompt_player_type("Player X");

    std::shared_ptr<bgf::Player<char>> p1;
    if (type1 == bgf::PlayerType::HUMAN)
        p1 = std::make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
    else if (type1 == bgf::PlayerType::AI)
        p1 = std::make_shared<SmartPlayerPyramid>(name1, 'X');
    else
        p1 = std::make_shared<bgf::RandomPlayer<char>>(name1, 'X');

    std::string name2 = prompt_player_name("Player O");
    bgf::PlayerType type2 = prompt_player_type("Player O");

    std::shared_ptr<bgf::Player<char>> p2;
    if (type2 == bgf::PlayerType::HUMAN)
        p2 = std::make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
    else if (type2 == bgf::PlayerType::AI)
        p2 = std::make_shared<SmartPlayerPyramid>(name2, 'O');
    else
        p2 = std::make_shared<bgf::RandomPlayer<char>>(name2, 'O');

    return { p1, p2 };
}

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")\n";
    std::cout << "Enter row (0-2) and col (0-4) inside the pyramid: ";

    while (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter 2 numbers (row col): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}