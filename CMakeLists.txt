cmake_minimum_required(VERSION 3.20)
project(boardgame)

set(CMAKE_CXX_STANDARD 20)

add_executable(boardgame
        main.cpp
        XO_Game.cpp
        SUS.cpp
        FourInRow.cpp
        5x5.cpp
        Word.cpp
        Misere_XO.cpp
        Diamond_XO.cpp
        TicTacToe4x4.cpp
        Pyramid_XO.cpp
        Numerical_XO.cpp
        Infinity.cpp
        Memory_XO.cpp
)