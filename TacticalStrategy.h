//
// Created by mangaranm on 11/6/2026.
//

#ifndef CONNECT4FINALPROJECT_TACTICALSTRATEGY_H
#define CONNECT4FINALPROJECT_TACTICALSTRATEGY_H
#include "AIStrategy.h"


class TacticalStrategy : public AIStrategy {
    public:
    TacticalStrategy();
    ~TacticalStrategy() override;
    int chooseMove(Board board, Piece piece) override;
};


#endif //CONNECT4FINALPROJECT_TACTICALSTRATEGY_H
