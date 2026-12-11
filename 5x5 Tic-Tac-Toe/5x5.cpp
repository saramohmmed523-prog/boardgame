#include "5x5.h"
#include <algorithm>
#include <iostream>
#include <limits>

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

int FiveByFiveBoard::count_seq(char symbol) const {
    int count = 0;

    for (int i = 0; i < 5;i++){
        for (int j = 0; j < 3;j++){
            if (board[i][j] == symbol && board[i][j+1] == symbol && board [i][j+2] == symbol)
                count++;
        }
    }
    for (int i = 0; i <= 3; i++){
        for (int j = 0; j < 5; j++){
            if (board[i][j] == symbol && board [i+1][j] == symbol && board[i+2][j] == symbol)
                count++;
        }
    }

    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            if (board[i][j] == symbol && board[i+1][j+1] == symbol && board[i+2][j+2] == symbol)
                count++;
        }
    }

    for (int i = 0; i < 3; i++){
        for (int j = 4; j > 3; j--){
            if (board[i][j] == symbol && board[i+1][j-1] == symbol && board[i+2][j-2] == symbol)
                count++;
        }
    }
    return count;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {

    if (n_moves != 24) {
        return false;
    }

    char s = player.get_symbol();
    char opp = (s == 'X') ? 'O' : 'X';

    return count_seq(s) > count_seq(opp);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {

    if (n_moves != 24) {
        return false;
    }

    char s = player.get_symbol();
    char opp = (s == 'X') ? 'O' : 'X';

    return count_seq(s) == count_seq(opp);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
   
    if (n_moves != 24) {
        return false;
    }

    char s = player.get_symbol();
    char opp = (s == 'X') ? 'O' : 'X';

    return count_seq(s) < count_seq(opp);
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}