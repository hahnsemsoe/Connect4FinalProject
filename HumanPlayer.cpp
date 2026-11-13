//
// Created by mangaranm on 11/5/2026.
//

#include "HumanPlayer.h"
#include <iostream>
#include <limits>

int HumanPlayer::getMove(const Board& board) {
    int column = -1;
    bool validMove = false;

    while (!validMove) {
        std::cout << "Enter a column (1-" << Board::COLS << "): ";

        if (!(std::cin >> column)) {
            if (std::cin.eof()) {
                throw std::runtime_error("Input closed");
            }
            std::cout << "Invalid input. Please enter a number." << std::endl;
            // fully clearing cin buffer
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        } else {
            column--; // convert from 1-7 to 0-6

            if (column < 0 || column >= Board::COLS) {
                std::cout << "Invalid column. Choose between 1 and " << Board::COLS << "." << std::endl;
            } else if (board.isColumnFull(column)) {
                std::cout << "That column is full. Choose another." << std::endl;
            } else {
                validMove = true;
            }
        }
    }

    return column;
}
std::string HumanPlayer::name() const {
    return "Human";
}