cmake_minimum_required(VERSION 4.3)
project(Connect4FinalProject)

set(CMAKE_CXX_STANDARD 17)

include_directories(. tests)
add_compile_options(-Wall -Wextra)

add_library(connect4_core
Board.cpp
Player.cpp
HumanPlayer.cpp
Game.cpp
AIPlayer.cpp
AIStrategy.cpp
RandomStrategy.cpp
TacticalStrategy.cpp
MinimaxStrategy.cpp)

add_executable(Connect4FinalProject main.cpp)
target_link_libraries(Connect4FinalProject connect4_core)

enable_testing()
foreach(t test_board test_random test_game test_human test_tactical test_minimax)
    add_executable(${t} tests/${t}.cpp)
    target_link_libraries(${t} connect4_core)
    add_test(NAME ${t} COMMAND ${t})
endforeach ()
