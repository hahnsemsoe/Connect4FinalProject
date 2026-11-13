//
// Created by hahnse on 11/5/2026.
//
#include "Game.h"
#include "HumanPlayer.h"
#include <iostream>
#include <memory>

int main() {
    std::cout << "=== Connect Four ===\n";
    try {
        char again = 'y';
        while (again == 'y' || again == 'Y') {
            Game game(std::make_unique<HumanPlayer>(Piece::Red),
                      std::make_unique<HumanPlayer>(Piece::Yellow));
            game.play();

            std::cout << "Play again? (y/n): ";
            std::cin >> again;
        }
    } catch (const std::exception& e) {
        std::cout << "\nExiting: " << e.what() << "\n";
    }
    return 0;
}