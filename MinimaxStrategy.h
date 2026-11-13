//
// Created by mangaranm on 11/6/2026.
//

#ifndef CONNECT4FINALPROJECT_MINIMAXSTRATEGY_H
#define CONNECT4FINALPROJECT_MINIMAXSTRATEGY_H
#include "AIStrategy.h"


class MinimaxStrategy : public AIStrategy {
    public:
    MinimaxStrategy();
    ~MinimaxStrategy() override;
    int chooseMove(Board board, Piece piece) override;
};


#endif //CONNECT4FINALPROJECT_MINIMAXSTRATEGY_H
