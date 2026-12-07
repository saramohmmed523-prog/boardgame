
#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class NumericalXOBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;

public:
    NumericalXOBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int number) const override;
};

class NumericalXOConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalXOConsoleUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;

    std::optional<bgf::Move<int>> get_human_move(
        const bgf::Player<int>& player) override;
};

void play_numerical_xo();
