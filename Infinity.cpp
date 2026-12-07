#include "Infinity.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>


InfinityBoard::InfinityBoard(): bgf::Board<char>(3, 3, BLANK) {}

bool InfinityBoard ::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    undo_history.push_back({ board, move_history, n_moves });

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
    
    if (board[0][0] == c &&
        board[1][1] == c &&
        board[2][2] == c) {
        return true;
    }

    if (board[0][2] == c &&
        board[1][1] == c &&
        board[2][0] == c) {
        return true;
}
    return false;
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const{return false;}

//undo moves
bool InfinityBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol()) {
        return false;
    }

    BoardState previous_state = undo_history.back();

    board = previous_state.board;
    move_history = previous_state.move_history;
    n_moves = previous_state.n_moves;

    undo_history.pop_back();

    return true;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - move_history.size());

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

//Minimax Player
InfinityMinimaxPlayer::InfinityMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}
char InfinityMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int InfinityMinimaxPlayer::evaluate(const bgf::Board<char>& sim_board) const {

    char opponent = opponent_symbol();

    int score = 0;

    int lines[8][3][2] = {
        {{0,0}, {0,1}, {0,2}},
        {{1,0}, {1,1}, {1,2}},
        {{2,0}, {2,1}, {2,2}},

        {{0,0}, {1,0}, {2,0}},
        {{0,1}, {1,1}, {2,1}},
        {{0,2}, {1,2}, {2,2}},

        {{0,0}, {1,1}, {2,2}},
        {{0,2}, {1,1}, {2,0}}
    };

    for (int i = 0; i < 8; i++) {

        int my_count = 0;
        int opponent_count = 0;
        int empty_count = 0;

        for (int j = 0; j < 3; j++) {

            char cell = sim_board.get_cell(
                lines[i][j][0],
                lines[i][j][1]
            );

            if (cell == symbol)
                my_count++;

            else if (cell == opponent)
                opponent_count++;

            else
                empty_count++;
        }

        if (opponent_count == 0) {
            if (my_count == 2 && empty_count == 1)
                score += 10;

            else if (my_count == 1 && empty_count == 2)
                score += 1;
        }

        if (my_count == 0) {
            if (opponent_count == 2 && empty_count == 1)
                score -= 10;

            else if (opponent_count == 1 && empty_count == 2)
                score -= 1;
        }
    }

    return score;
}

int InfinityMinimaxPlayer::minimax(bgf::Board<char>& sim_board,int depth,bool is_maximizing) const {

    const int MAX_DEPTH = 6;

    bgf::Player<char> self_probe(this->name,this->symbol,bgf::PlayerType::AI);

    bgf::Player<char> opp_probe("Opponent",opponent_symbol(),bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 100 - depth;

    if (sim_board.is_win(opp_probe)) return depth - 100;

    if (depth >= MAX_DEPTH) return evaluate(sim_board);

    if (is_maximizing) {

        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            int score = minimax(sim_board,depth + 1,false);
            best_score = std::max(best_score, score);

            sim_board.undo_move(move);
        }

        return best_score;
    }

    else {

        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            int score = minimax(sim_board,depth + 1,true);
            best_score = std::min(best_score, score);

            sim_board.undo_move(move);
        }

        return best_score;
    }
}

    std::optional<bgf::Move<char>> InfinityMinimaxPlayer::choose_move() {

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


InfinityConsoleUI::InfinityConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<InfinityMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}