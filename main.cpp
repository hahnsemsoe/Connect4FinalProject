//
// Created by hahnse on 11/5/2026.
//
#include "Game.h"
#include "HumanPlayer.h"
#include <iostream>
#include <memory>

#include "AIPlayer.h"
#include "RandomStrategy.h"

int main() {
    std::cout << "=== Connect Four ===\n";
    try {
        char again = 'y';
        while (again == 'y' || again == 'Y') {
            int mode = 0;
            while (mode != 1 && mode != 2) {
                std::cout<< "1) Human vs Human\n2) Human vs Easy AI (Random)\n";
                if (!(std::cin >> mode)) {
                    if (std::cin.eof()) {
                        throw std::runtime_error("Input closed");
                    }
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                }
            }
            std::unique_ptr<Player> p1 = std::make_unique<HumanPlayer>(Piece::Red);
            std::unique_ptr<Player> p2;
            if (mode == 1) {
                p2 = std::make_unique<HumanPlayer>(Piece::Yellow);
            } else {
                p2 = std::make_unique<AIPlayer>(Piece::Yellow, new RandomStrategy());
            }
            Game game(std::move(p1), std::move(p2));
            game.play();

            std::cout << "Play again? (y/n): ";
            std::cin >> again;
        }
    } catch (const std::exception& e) {
        std::cout << "\nExiting: " << e.what() << "\n";
    }
    return 0;
}
