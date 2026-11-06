cmake_minimum_required(VERSION 4.3)
project(Connect4FinalProject)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(Connect4FinalProject
        Game.cpp
        Game.h
        main.cpp
        Board.cpp
        Board.h
        Player.cpp
        Player.h
        HumanPlayer.cpp
        HumanPlayer.h
        AIPlayer.cpp
        AIPlayer.h
        AIStrategy.cpp
        AIStrategy.h
        RandomStrategy.cpp
        RandomStrategy.h
        TacticalStrategy.cpp
        TacticalStrategy.h
        MinimaxStrategy.cpp
        MinimaxStrategy.h)
