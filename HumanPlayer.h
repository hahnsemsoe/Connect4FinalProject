//
// Created by mangaranm on 11/5/2026.
//

#ifndef CONNECT4FINALPROJECT_HUMANPLAYER_H
#define CONNECT4FINALPROJECT_HUMANPLAYER_H

#include "Player.h"

class HumanPlayer : public Player {
public:
    HumanPlayer(Piece piece) : Player(piece) {}

    int getMove(const Board& board) override;
    std::string name() const override;
};


#endif //CONNECT4FINALPROJECT_HUMANPLAYER_H
