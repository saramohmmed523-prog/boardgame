
#include "fourinrow.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== XOBoard ====================

fourinrowBoard::fourinrowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}
bool fourinrowBoard::update_board(const bgf::Move<char>& move) {
 int column = move.get_y();
    char sym = move.get_symbol();
if (column<0||column>=columns) {
    return false;
}
    for (int row=rows-1; row>=0; --row) {
        if (board[row][column] == BLANK) {
            board[row][column] = sym;
            n_moves++;
            return true;

        }
    }
    return false;
}


bool fourinrowBoard::undo_move(const bgf::Move<char>& move) {
    int column = move.get_y();

    if (column < 0 || column >= columns) {
        return false;
    }

    for (int row =0; row <rows; ++row) {
        if (board[row][column] != BLANK) {
            board[row][column] = BLANK;
            --n_moves;
            return true;
        }
    }

    return false;
}


bool fourinrowBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns - 3; j++) {
            if (board[i][j] == s &&
                board[i][j+1] == s &&
                board[i][j+2] == s &&
                board[i][j+3] == s) {
                return true;
                }
        }
    }
    for (int i = 0; i < rows - 3; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == s &&
                board[i+1][j] == s &&
                board[i+2][j] == s &&
                board[i+3][j] == s) {
                return true;
                }
        }
    }

    for (int i = 0; i < rows - 3; i++) {
        for (int j = 0; j < columns - 3; j++) {
            if (board[i][j] == s &&
                board[i+1][j+1] == s &&
                board[i+2][j+2] == s &&
                board[i+3][j+3] == s) {
                return true;
                }
        }
    }
    for (int i = 0; i < rows - 3; i++) {
        for (int j = 3; j < columns; j++) {
            if (board[i][j] == s &&
                board[i+1][j-1] == s &&
                board[i+2][j-2] == s &&
                board[i+3][j-3] == s) {
                return true;
                }
        }
    }

    return false;
}
bool fourinrowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 42 && !is_win(player);
}
std::unique_ptr<bgf::Board<char>> fourinrowBoard::clone() const {
    return std::make_unique<fourinrowBoard>(*this);
}

std::vector<bgf::Move<char>> fourinrowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(columns);

        for (int j = 0; j < columns; ++j) {
            if (board[0][j] == BLANK) {
                moves.emplace_back(0, j, symbol);
            }
        }

    return moves;
}

// ==================== XOMinimaxPlayer ====================

fourinrowMinimaxPlayer::fourinrowMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char fourinrowMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int fourinrowMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;

    if (depth >= 4) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }

        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }

        return best_score;
    }
}

std::optional<bgf::Move<char>> fourinrowMinimaxPlayer::choose_move() {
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
// ==================== fourinrowConsoleUI ====================

fourinrowConsoleUI::fourinrowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
fourinrowConsoleUI::setup_players() {

    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {

            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

            case bgf::PlayerType::AI:
                return std::make_shared<fourinrowMinimaxPlayer>(name, symbol);

            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(
                    name, symbol, bgf::PlayerType::HUMAN
                );
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
fourinrowConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int column;

    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol()
              << "), choose a column (0 to 6): ";

    while (!(std::cin >> column) || column < 0 || column >= 7) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        std::cout << "Invalid input. Please choose a column (0 to 6): ";
    }

    return bgf::Move<char>(0, column, player.get_symbol());
}

