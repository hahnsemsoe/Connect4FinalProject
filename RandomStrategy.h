//
// Created by mangaranm on 11/6/2026.
//

#ifndef CONNECT4FINALPROJECT_RANDOMSTRATEGY_H
#define CONNECT4FINALPROJECT_RANDOMSTRATEGY_H
#include <cstdlib>
#include "AIStrategy.h"


class RandomStrategy : public AIStrategy {
    public:
    RandomStrategy() = default;
    ~RandomStrategy() override = default;
    std::string name() const override {return "Random";};
    int chooseMove(const Board& board, Piece piece) override {
        while (true) {
            int randomValue = std::rand() % 7;  // random number 0-6
            if (!board.isColumnFull(randomValue)) {
                return randomValue;
            }
        }
    }
};


#endif //CONNECT4FINALPROJECT_RANDOMSTRATEGY_H
