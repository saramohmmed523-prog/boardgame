#include "Diamond_XO.h"
#include <limits>
#include <algorithm>
#include <iostream>
#include <string>
#include <cmath>
#include <utility>

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(7, 7, ' ') {
}
bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if ( !in_bounds(x, y) ||  abs(x-3) + abs(y-3) > 3 || board[x][y] != ' ' )  {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}
bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if ( !in_bounds(x, y) ||  abs(x-3) + abs(y-3) > 3 || board[x][y] == ' ') {
        return false;
    }

    board[x][y] = ' ';
    --n_moves;
    return true;
}
unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    auto inside = [&](int r, int c) {
        return in_bounds(r, c) && abs(r - 3) + abs(c - 3) <= 3;
    };

    int dr[4] = {0, 1, 1, 1};
    int dc[4] = {1, 0, 1, -1};
    int maxLen[4] = {0, 0, 0, 0};  
    for (int d = 0; d < 4; ++d)
        for (int r = 0; r < 7; ++r)
            for (int c = 0; c < 7; ++c) {
                if (!inside(r, c) || board[r][c] != s) continue;
                if (inside(r - dr[d], c - dc[d]) && board[r - dr[d]][c - dc[d]] == s) continue;

                int len = 0;
                for (int cr = r, cc = c; inside(cr, cc) && board[cr][cc] == s; cr += dr[d], cc += dc[d])
                    ++len;
                maxLen[d] = max(maxLen[d], len);
            }

    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            if (i != j && maxLen[i] >= 3 && maxLen[j] >= 4)
                return true;
    return false;
}
vector<vector<char>> DiamondBoard::get_display_matrix() const {
    vector<vector<char>> display(7, vector<char>(7, '#')) ;
    for(int r=0; r <7 ; ++r){
        for(int c = 0; c < 7 ; ++c ){
            if(abs(r-3) + abs(c-3) <= 3){
                display[r][c] = board[r][c];
            }
         
        }
    }
    return display;


}

                      

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 25) && !is_win(player);
}

vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            if ( abs(r-3) + abs(c-3) <= 3 && board[r][c] == ' ') {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}


DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char DiamondMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}
int DiamondMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, int alpha , int beta, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;

     int best_score;
    if (is_maximizing) {
        best_score = numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = max(best_score, minimax(sim_board, depth + 1, alpha , beta,false));
            sim_board.undo_move(move);
            alpha=max(alpha , best_score) ;
            if(beta <=alpha)break;
        }
       
    }
    else {
        best_score = numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = min(best_score, minimax(sim_board, depth + 1, alpha ,beta, true));
            sim_board.undo_move(move);
             beta=min(beta , best_score) ;
            if(beta <=alpha)break;
        }
    }
     return best_score;
}
 
optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, numeric_limits<int>::min() ,numeric_limits<int>::max() , false );
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}


  DiamondConsoleUI::  DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}
array<shared_ptr<bgf::Player<char>>, 2>  DiamondConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
             case bgf::PlayerType::AI:
               return make_shared<DiamondMinimaxPlayer>(name, symbol);
            case bgf::PlayerType::HUMAN:
         default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and col 0 to 6 (inside diamond): ";

    while (!(cin >> x >> y) || x < 0 || x > 6|| y < 0 || y > 6) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
