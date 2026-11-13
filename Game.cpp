#include "Game.h"
#include <iostream>
#include <stdexcept>

Game::Game(std::unique_ptr<Player> p1, std::unique_ptr<Player> p2) {
    players_[0] = std::move(p1);
    players_[1] = std::move(p2);
}

GameResult Game::play(bool verbose) {
    int turn = 0;
    while (true) {
        Player& current = *players_[turn];
        if (verbose) {
            board_.print(std::cout);
            std::cout << "Player " << turn + 1
                      << (current.piece() == Piece::Red ? " (X)" : " (O)") << "\n";
        }

        int col = current.getMove(board_);
        if (!board_.dropPiece(col, current.piece())) {
            throw std::logic_error(current.name() + " returned an invalid move");
        }

        if (board_.checkWin(current.piece())) {
            if (verbose) {
                board_.print(std::cout);
                std::cout << "Player " << turn + 1 << " wins!\n";
            }
            return turn == 0 ? GameResult::Player1Win : GameResult::Player2Win;
        }
        if (board_.isFull()) {
            if (verbose) {
                board_.print(std::cout);
                std::cout << "It's a draw!\n";
            }
            return GameResult::Draw;
        }
        turn = 1 - turn;
    }
}