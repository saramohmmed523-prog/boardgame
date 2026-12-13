#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "SUS.h"
#include "FourInRow.h"
#include "5x5.h"
#include "Word.h"
#include "Misere_XO.h"
#include "Diamond_XO.h"
#include "TicTacToe4x4.h"
#include "Pyramid_XO.h"
#include "Numerical_XO.h"
#include "Infinity.h"
#include "Memory_XO.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <memory>

// ==================== Team Games ====================

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    auto ui = std::make_shared<fourinrowConsoleUI>();
    auto board = std::make_shared<fourinrowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_five_by_five() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere_xo() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond_xo() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_4x4() {
    auto ui = std::make_shared<ConsoleUI4x4>();
    auto board = std::make_shared<Board4x4>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical_xo() {
    auto ui = std::make_shared<NumericalXOConsoleUI>();
    auto board = std::make_shared<NumericalXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity_xo() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory_xo() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ==================== Main Menu ====================

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    while (true) {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << " 1. SUS\n"
                  << " 2. Four-in-a-row\n"
                  << " 3. 5x5 Tic-Tac-Toe\n"
                  << " 4. Word Tic-Tac-Toe\n"
                  << " 5. Misere Tic-Tac-Toe\n"
                  << " 6. Diamond Tic-Tac-Toe\n"
                  << " 7. 4x4 Tic-Tac-Toe\n"
                  << " 8. Pyramid Tic-Tac-Toe\n"
                  << " 9. Numerical Tic-Tac-Toe\n"
                  << "10. Infinity Tic-Tac-Toe\n"
                  << "11. Memory Tic-Tac-Toe\n"
                  << "12. Classic X-O (Demo)\n"
                  << " 0. Exit\n"
                  << "==============================\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            std::cout << "Goodbye!\n";
            break;
        }

        switch (choice) {
            case 1:  play_sus(); break;
            case 2:  play_four_in_a_row(); break;
            case 3:  play_five_by_five(); break;
            case 4:  play_word(); break;
            case 5:  play_misere_xo(); break;
            case 6:  play_diamond_xo(); break;
            case 7:  play_4x4(); break;
            case 8:  play_pyramid(); break;
            case 9:  play_numerical_xo(); break;
            case 10: play_infinity_xo(); break;
            case 11: play_memory_xo(); break;
            case 12: play_xo(); break;
            default: std::cout << "Invalid choice. Try again.\n"; break;
        }
    }

    return 0;
}