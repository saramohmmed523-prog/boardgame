#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Infinity.h"      // ملف سارة (تأكدي إنه بنفس الاسم ده في الفولدر)
#include "Numerical_XO.h"  // ملف تقى (تأكدي إنه بنفس الاسم ده في الفولدر)
#include <iostream>
#include <limits>
#include <memory>

// هنا هنعمل include لباقي ملفات ألعاب التيم لما تخلص
// #include "Memory_Game.h"

// ================= دوال تشغيل الألعاب =================

// مثال X-O الجاهز من الفريموورك
void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// 9. لعبة تقى (Numerical Tic-Tac-Toe) - جاهزة!
void play_numerical_xo() {
    auto ui = std::make_shared<NumericalXOConsoleUI>();
    auto board = std::make_shared<NumericalXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

// 11. لعبة سارة (Infinity Tic-Tac-Toe) - جاهزة!
void play_infinity_xo() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ================= باقي الألعاب (Coming Soon) =================

void play_sus() {
    std::cout << "\nSUS Game is coming soon...\n";
}

void play_four_in_a_row() {
    std::cout << "\nFour-in-a-row Game is coming soon...\n";
}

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

void play_4x4_xo() {
    std::cout << "\n4x4 Tic-Tac-Toe is coming soon...\n";
}

void play_pyramid_xo() {
    std::cout << "\nPyramid Tic-Tac-Toe is coming soon...\n";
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

// ================= القائمة الرئيسية =================

int main() {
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
            case 7:  play_4x4_xo(); break;
            case 8:  play_pyramid_xo(); break;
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