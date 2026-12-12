#pragma once
#include "BoardGame_Framework.h"
#include<vector>
#include<array>
#include<memory>
#include<optional>

using namespace std;
class MemoryBoard : public bgf::Board<char>{
    public:
    MemoryBoard();

 vector<vector<char>> get_display_matrix() const override;
    bool update_board(const bgf::Move<char>& move) override;
     bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;


};
class MemoryConsoleUI :  public bgf::ConsoleUI<char> {
    public:
    MemoryConsoleUI();
      array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
      optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};