
#include "Numerical_XO.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== NumericalXOBoard ====================

NumericalXOBoard::NumericalXOBoard()
    : bgf::Board<int>(3, 3, BLANK) {
}

bool NumericalXOBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int number = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (number < 1 || number > 9) {
        return false;
    }

    bool odd_turn = (n_moves % 2 == 0);

    if ((odd_turn && number % 2 == 0) ||
        (!odd_turn && number % 2 != 0)) {
        return false;
    }

    if (std::find(
        board[0].begin(), board[0].end(), number) != board[0].end()) {
        return false;
    }

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == number)
                return false;
        }
    }

    board[x][y] = number;
    ++n_moves;

    return true;
}

bool NumericalXOBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;

    return true;
}

bool NumericalXOBoard::is_win(
    const bgf::Player<int>& player) const {

    (void)player;

    for (int i = 0; i < 3; ++i) {

        // Check rows
        if (board[i][0] != BLANK &&
            board[i][1] != BLANK &&
            board[i][2] != BLANK &&
            board[i][0] + board[i][1] + board[i][2] == 15) {
            return true;
        }

        // Check columns
        if (board[0][i] != BLANK &&
            board[1][i] != BLANK &&
            board[2][i] != BLANK &&
            board[0][i] + board[1][i] + board[2][i] == 15) {
            return true;
        }
    }

    // Check diagonals
    return
        (board[0][0] != BLANK &&
         board[1][1] != BLANK &&
         board[2][2] != BLANK &&
         board[0][0] + board[1][1] + board[2][2] == 15)

        ||

        (board[0][2] != BLANK &&
         board[1][1] != BLANK &&
         board[2][0] != BLANK &&
         board[0][2] + board[1][1] + board[2][0] == 15);
}

bool NumericalXOBoard::is_draw(
    const bgf::Player<int>& player) const {

    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> NumericalXOBoard::clone() const {
    return std::make_unique<NumericalXOBoard>(*this);
}

std::vector<bgf::Move<int>>
NumericalXOBoard::get_valid_moves(int number) const {

    std::vector<bgf::Move<int>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, number);
            }
        }
    }

    return moves;
}


// ==================== NumericalXOConsoleUI ====================

NumericalXOConsoleUI::NumericalXOConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2>
NumericalXOConsoleUI::setup_players() {

    std::string name1, name2;

    std::cout << "Enter Player 1 name (Odd numbers): ";
    std::getline(std::cin >> std::ws, name1);

    std::cout << "Enter Player 2 name (Even numbers): ";
    std::getline(std::cin >> std::ws, name2);

    auto player1 = std::make_shared<bgf::Player<int>>(
        name1, 1, bgf::PlayerType::HUMAN);

    auto player2 = std::make_shared<bgf::Player<int>>(
        name2, 2, bgf::PlayerType::HUMAN);

    return {player1, player2};
}

std::optional<bgf::Move<int>>
NumericalXOConsoleUI::get_human_move(
    const bgf::Player<int>& player) {

    int x, y, number;

    std::cout << "\n" << player.get_name()
              << ", enter x and y (0 to 2): ";

    if (player.get_symbol() == 1)
        std::cout << "Choose an odd number (1, 3, 5, 7, 9): ";
    else
        std::cout << "Choose an even number (2, 4, 6, 8): ";

    while (true) {

        if (std::cin >> x >> y >> number) {

            if (x >= 0 && x <= 2 &&
                y >= 0 && y <= 2 &&
                number >= 1 && number <= 9 &&
                ((player.get_symbol() == 1 && number % 2 != 0) ||
                 (player.get_symbol() == 2 && number % 2 == 0))) {

                break;
            }
        }

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Please try again: ";
    }

    return bgf::Move<int>(x, y, number);
}


// ==================== Play Numerical XO ====================

void play_numerical_xo() {

    auto ui = std::make_shared<NumericalXOConsoleUI>();
    auto board = std::make_shared<NumericalXOBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);

    game.run();
}
