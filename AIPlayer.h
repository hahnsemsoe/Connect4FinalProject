//
// Created by mangaranm on 11/5/2026.
//

#ifndef CONNECT4FINALPROJECT_AIPLAYER_H
#define CONNECT4FINALPROJECT_AIPLAYER_H
#include <string>

#include "Board.h"
#include "Player.h"
#include "AIStrategy.h"


class AIPlayer : public Player {
    AIStrategy* strategy_;
public:
    AIPlayer(Piece piece, AIStrategy* strategy) : Player(piece), strategy_{strategy} {}
    ~AIPlayer() override {delete strategy_;}
    AIPlayer(const AIPlayer&) = delete;
    AIPlayer& operator=(const AIPlayer&) = delete;


    int getMove(const Board& board) override {
        return strategy_->chooseMove(board, piece_);
    };
    std::string name() const override {
        return "AI (" + strategy_->name() + ")";
    };
};


#endif //CONNECT4FINALPROJECT_AIPLAYER_H
