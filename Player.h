//
// Created by hahnse on 11/5/2026.
//

#ifndef CONNECT4FINALPROJECT_PLAYER_H
#define CONNECT4FINALPROJECT_PLAYER_H

#include "Board.h"      // for Piece
#include <string>

class Player {
public:
    explicit Player(Piece piece) : piece_(piece) {}

    virtual ~Player() = default;

    // pure virtual (abstract), class can't be instantiated
    // returns column (0-6) for piece to be put/played
    virtual int getMove(const Board& board) = 0;
    virtual std::string name() const = 0;

    Piece piece() const {
        return piece_;
    }

protected:
    Piece piece_;
};


#endif //CONNECT4FINALPROJECT_PLAYER_H
