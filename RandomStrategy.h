//
// Created by mangaranm on 11/6/2026.
//

#ifndef CONNECT4FINALPROJECT_RANDOMSTRATEGY_H
#define CONNECT4FINALPROJECT_RANDOMSTRATEGY_H
#include "AIStrategy.h"


class RandomStrategy : public AIStrategy {
    public:
    RandomStrategy();
    ~RandomStrategy() override;
    int chooseMove(Board board, Piece piece) override {
        bool validMove = false;
        while (!validMove) {
            int randomValue = std::rand() % 7 + 1;  // random number 1-7
            if (!board.isColumnFull(randomValue)) {
                return randomValue - 1;             // from 1-7 to 0-6
            }
        }
    }
};


#endif //CONNECT4FINALPROJECT_RANDOMSTRATEGY_H
