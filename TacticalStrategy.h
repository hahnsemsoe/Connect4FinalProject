//
// Created by mangaranm on 11/6/2026.
//

#ifndef CONNECT4FINALPROJECT_TACTICALSTRATEGY_H
#define CONNECT4FINALPROJECT_TACTICALSTRATEGY_H

#include "AIStrategy.h"

// Rules in order:
// 1. If there's a winning move, play it.
// 2. If the opponent has a winning move next turn, block that move.
// 3. Otherwise, pick a column that does not give the opponent a win on top of my piece.
// For all rules, prefer center columns since they're more advantageous.
class TacticalStrategy : public AIStrategy {
private:
    // Columns in the order we prefer them: center first, then outward.
    static constexpr int COLUMN_ORDER[Board::COLS] = {3, 2, 4, 1, 5, 0, 6};

    // Returns the other player's piece.
    static Piece otherPiece(Piece p);

    // Does dropping p into col win immediately?
    static bool winsImmediately(const Board& board, int col, Piece p);

    // If I drop a piece into col, can the opponent win by playing on top of it?
    static bool givesOpponentWin(const Board& board, int col, Piece me);
public:
    TacticalStrategy() = default;
    ~TacticalStrategy() override = default;
    int chooseMove(const Board& board, Piece piece) override;
    std::string name() const override;
};


#endif //CONNECT4FINALPROJECT_TACTICALSTRATEGY_H