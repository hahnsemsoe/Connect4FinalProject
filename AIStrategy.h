//
// Created by mangaranm on 11/6/2026.
//

#ifndef CONNECT4FINALPROJECT_AISTRATEGY_H
#define CONNECT4FINALPROJECT_AISTRATEGY_H

#include "Board.h"
#include <string>

class AIStrategy {
public:
    virtual ~AIStrategy() = default;
    // returns column (0-6) for piece to be put/played
    virtual int chooseMove(const Board& board, Piece piece) = 0;
    virtual std::string name() const = 0;
};


#endif //CONNECT4FINALPROJECT_AISTRATEGY_H
