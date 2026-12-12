#include "Word.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <fstream>
#include <cctype>
#include <stdexcept>
#include <string>

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary();
}

void WordBoard::load_dictionary() {
    std::ifstream file("dic.txt");
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open dic.txt");
    }

    std::string word;
    while (file >> word) {
        if (word.length() == 3) {
            dictionary.push_back(word);
        }
    }
    file.close();
}

bool WordBoard::is_valid_word(const std::string& word) const {
    return std::find(dictionary.begin(), dictionary.end(), word) != dictionary.end();
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!isalpha(static_cast<unsigned char>(sym)))
    return false;

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool WordBoard::check_word(const std::string& word) const {
    return is_valid_word(word);
}

bool WordBoard::is_win(const bgf::Player<char>& player) const
{
    for (int i = 0; i < 3; i++)
    {
        std::string word = "";

        for (int j = 0; j < 3; j++)
        {
            word += board[i][j];
        }

        if (word.find(BLANK) == std::string::npos && check_word(word))
            return true;
    }

    for (int j = 0; j < 3; j++)
    {
        std::string word = "";

        for (int i = 0; i < 3; i++)
        {
            word += board[i][j];
        }

        if (word.find(BLANK) == std::string::npos && check_word(word))
            return true;
    }

    std::string word = "";

    for (int i = 0; i < 3; i++)
    {
        word += board[i][i];
    }

    if (word.find(BLANK) == std::string::npos && check_word(word))
        return true;

    word = "";

    for (int i = 0; i < 3; i++)
    {
        word += board[i][2 - i];
    }

    if (word.find(BLANK) == std::string::npos && check_word(word))
        return true;

    return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

