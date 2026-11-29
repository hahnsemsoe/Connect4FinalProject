//
// Created by hahnse on 11/5/2026.
//
#include <ctime>

#include "Game.h"
#include "HumanPlayer.h"
#include <iostream>
#include <memory>

#include "AIPlayer.h"
#include "MinimaxStrategy.h"
#include "RandomStrategy.h"
#include "TacticalStrategy.h"

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    std::cout << "=== Connect Four ===\n";
    try {
        char again = 'y';
        while (again == 'y' || again == 'Y') {
            int mode = 0;
            while (mode < 1 || mode > 5) {
                std::cout<< "1) Human vs Human\n2) Human vs Easy AI (Random)\n"
                            "3) Human vs Medium AI (Tactical) \n"
                            "4) Human vs Hard AI (Minimax) \n"
                            "5) Watch: Tactical vs Minimax\n";
                if (!(std::cin >> mode)) {
                    if (std::cin.eof()) {
                        throw std::runtime_error("Input closed");
                    }
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                }
            }
            std::unique_ptr<Player> p1, p2;
            switch (mode) {
                case 1:
                    p1 = std::make_unique<HumanPlayer>(Piece::Red);
                    p2 = std::make_unique<HumanPlayer>(Piece::Yellow);
                    break;
                case 2:
                    p1 = std::make_unique<HumanPlayer>(Piece::Red);
                    p2 = std::make_unique<AIPlayer>(Piece::Yellow, new RandomStrategy());
                    break;
                case 3:
                    p1 = std::make_unique<HumanPlayer>(Piece::Red);
                    p2 = std::make_unique<AIPlayer>(Piece::Yellow, new TacticalStrategy());
                    break;
                case 4:
                    p1 = std::make_unique<HumanPlayer>(Piece::Red);
                    p2 = std::make_unique<AIPlayer>(Piece::Yellow, new MinimaxStrategy(5, true));
                    break;
                default:    // 5
                    p1 = std::make_unique<AIPlayer>(Piece::Red, new TacticalStrategy());
                    p2 = std::make_unique<AIPlayer>(Piece::Yellow, new MinimaxStrategy(5, true));
                    break;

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
