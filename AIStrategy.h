//
// Created by mangaranm on 11/6/2026.
//

#ifndef CONNECT4FINALPROJECT_AISTRATEGY_H
#define CONNECT4FINALPROJECT_AISTRATEGY_H

#include "Board.h"

class AIStrategy {
public:
    virtual ~AIStrategy() = default;
    virtual int chooseMove(const Board& board, Piece piece) = 0;
};


#endif //CONNECT4FINALPROJECT_AISTRATEGY_H
