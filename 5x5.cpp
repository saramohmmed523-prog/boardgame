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
    for (int i = 0; i < 3; i++){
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
        for (int j = 4; j >= 2; j--){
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


FiveByFiveMinimaxPlayer::FiveByFiveMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FiveByFiveMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FiveByFiveMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 1000 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 1000;
    if (sim_board.is_draw(self_probe)) return 0;

    if (depth == 3){
        return evaluate(sim_board);
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();

    for (const auto& move : sim_board.get_valid_moves(this->symbol)) {

        sim_board.update_board(move);

        best_score = std::max(
            best_score,
            minimax(sim_board, depth + 1, false)
        );

        sim_board.undo_move(move);
    }

    return best_score;
}

else {

    int best_score = std::numeric_limits<int>::max();

    for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {

        sim_board.update_board(move);

        best_score = std::min(
            best_score,
            minimax(sim_board, depth + 1, true)
        );

        sim_board.undo_move(move);
    }
    return best_score;
}
}

int FiveByFiveMinimaxPlayer::evaluate(const bgf::Board<char>& sim_board) const {

    const auto& b = sim_board.get_board_matrix();

    int my_score = 0;
    int opp_score = 0;

    char my_symbol = this->symbol;
    char opp = opponent_symbol();

    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            for (int d = 0; d < 4; d++) {

                int x = i + 2 * dx[d];
                int y = j + 2 * dy[d];

                if (x < 0 || x >= 5 || y < 0 || y >= 5)continue;

                if (b[i][j] == my_symbol &&
                    b[i + dx[d]][j + dy[d]] == my_symbol &&
                    b[x][y] == my_symbol) {
                    my_score++;
                }

                if (b[i][j] == opp &&
                    b[i + dx[d]][j + dy[d]] == opp &&
                    b[x][y] == opp) {
                    opp_score++;
                }
            }
        }
    }
    return my_score - opp_score;
}
    
std::optional<bgf::Move<char>> FiveByFiveMinimaxPlayer::choose_move() {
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

FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(5) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FiveByFiveMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}