#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "SUS.h"
#include "FourInRow.h"
#include "TicTacToe4x4.h"
#include "Pyramid_XO.h"
#include "Numerical_XO.h"
#include "Infinity.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <memory>

// ==================== Play XO ====================

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ==================== Play SUS ====================

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ==================== Play Four-in-a-row ====================

void play_four_in_a_row() {
    auto ui = std::make_shared<fourinrowConsoleUI>();
    auto board = std::make_shared<fourinrowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ==================== Play 4x4 Tic-Tac-Toe ====================

void play_4x4() {
    auto ui = std::make_shared<ConsoleUI4x4>();
    auto board = std::make_shared<Board4x4>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ==================== Play Pyramid Tic-Tac-Toe ====================

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ==================== Play Numerical XO ====================

void play_numerical_xo() {
    auto ui = std::make_shared<NumericalXOConsoleUI>();
    auto board = std::make_shared<NumericalXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

// ==================== Play Infinity XO ====================

void play_infinity_xo() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ==================== Coming Soon ====================

void play_5x5_xo() {
    std::cout << "\n5x5 Tic-Tac-Toe is coming soon...\n";
}

void play_word_xo() {
    std::cout << "\nWord Tic-Tac-Toe is coming soon...\n";
}

void play_misere_xo() {
    std::cout << "\nMisere Tic-Tac-Toe is coming soon...\n";
}

void play_diamond_xo() {
    std::cout << "\nDiamond Tic-Tac-Toe is coming soon...\n";
}

void play_obstacles_xo() {
    std::cout << "\nObstacles Tic-Tac-Toe is coming soon...\n";
}

void play_ultimate_xo() {
    std::cout << "\nUltimate Tic-Tac-Toe is coming soon...\n";
}

void play_memory_xo() {
    std::cout << "\nMemory Tic-Tac-Toe is coming soon...\n";
}

// ==================== Main Menu ====================

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    while (true) {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << " 1. SUS (Ready)\n"
                  << " 2. Four-in-a-row (Ready)\n"
                  << " 3. 5x5 Tic-Tac-Toe\n"
                  << " 4. Word Tic-Tac-Toe\n"
                  << " 5. Misere Tic-Tac-Toe\n"
                  << " 6. Diamond Tic-Tac-Toe\n"
                  << " 7. 4x4 Tic-Tac-Toe (Ready)\n"
                  << " 8. Pyramid Tic-Tac-Toe (Ready)\n"
                  << " 9. Numerical Tic-Tac-Toe (Ready)\n"
                  << "10. Obstacles Tic-Tac-Toe\n"
                  << "11. Infinity Tic-Tac-Toe (Ready)\n"
                  << "12. Ultimate Tic-Tac-Toe\n"
                  << "13. Memory Tic-Tac-Toe\n"
                  << "14. Classic X-O (Demo)\n"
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
            case 3:  play_5x5_xo(); break;
            case 4:  play_word_xo(); break;
            case 5:  play_misere_xo(); break;
            case 6:  play_diamond_xo(); break;
            case 7:  play_4x4(); break;
            case 8:  play_pyramid(); break;
            case 9:  play_numerical_xo(); break;
            case 10: play_obstacles_xo(); break;
            case 11: play_infinity_xo(); break;
            case 12: play_ultimate_xo(); break;
            case 13: play_memory_xo(); break;
            case 14: play_xo(); break;
            default: std::cout << "Invalid choice. Try again.\n"; break;
        }
    }

    return 0;
}