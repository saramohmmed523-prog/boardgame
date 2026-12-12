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

std::vector<bgf::Move<char>>
WordBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i){
        for (int j = 0; j < columns; ++j){
            if (board[i][j] == BLANK){
                for (char letter = 'A'; letter <= 'Z'; ++letter){
                    moves.emplace_back(i, j, letter);
                }
            }
        }
    }
    return moves;
}


WordMinimaxPlayer::WordMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI){
}

int WordMinimaxPlayer::minimax(
    bgf::Board<char>& sim_board,int depth, bool is_maximizing) const
{
    bgf::Player<char> self_probe(
        this->name, this->symbol, bgf::PlayerType::AI
    );

    if (sim_board.is_win(self_probe))
    {
        return is_maximizing ? depth - 10 : 10 - depth;
    }

    if (sim_board.is_draw(self_probe))
        return 0;

    if (depth == 2)
        return 0;

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : sim_board.get_valid_moves(this->symbol))
        {
            if (!sim_board.update_board(move))
                continue;

            int score = minimax(sim_board, depth + 1, false);

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
        }

        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : sim_board.get_valid_moves(this->symbol))
        {
            if (!sim_board.update_board(move))
                continue;

            int score = minimax(sim_board, depth + 1, true);

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
        }

        return best_score;
    }
}

std::optional<bgf::Move<char>> WordMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<WordMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>>
WordConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y;
    char letter;

    while (true)
    {
        std::cout << player.get_name() << ", enter row, column and letter: ";

        if (!(std::cin >> x >> y >> letter))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input! Try again.\n";
            continue;
        }

        if (!((letter >= 'A' && letter <= 'Z') ||
              (letter >= 'a' && letter <= 'z')))
        {
            std::cout << "Invalid letter! Try again.\n";
            continue;
        }

        letter = static_cast<char>(
            std::toupper(static_cast<unsigned char>(letter))
        );

        if (x < 0 || x > 2 || y < 0 || y > 2)
        {
            std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
            continue;
        }

        return bgf::Move<char>(x, y, letter);
    }
}