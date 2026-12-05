#include "Infinity.h"
#include <algorithm>
#include <iostream>


InfinityBoard::InfinityBoard(): bgf::Board<char>(3, 3, BLANK) {}

bool InfinityBoard ::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (move_history.size() == 6){
        auto old_move = move_history.front();
        board[old_move.first][old_move.second] = BLANK;
        move_history.pop_front();
    }

    board[x][y] = sym;
    move_history.push_back({x, y});
    n_moves++;

    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    char c = player.get_symbol();

    for (int i = 0; i < 3;i++){
        if ((board[i][0] == c && board[i][1] == c && board[i][2] == c)){
            return true;
        }
    }

    for (int j = 0; j < 3;j++){
        if ((board[0][j] == c && board[1][j] == c && board[2][j] == c)){
            return true;
        }
    }
    
    for (int i = 0; i < 3;i++){
        if ((board[i][i] == c && board[i][i] == c && board[i][i] == c)){
            return true;
        }
    }
    return false;
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const{return false;}

//undo move
//clone
// get_valid_moves

InfinityConsoleUI::InfinityConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}