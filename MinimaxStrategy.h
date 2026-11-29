//
// Created by mangaranm on 11/6/2026.
//

#ifndef CONNECT4FINALPROJECT_MINIMAXSTRATEGY_H
#define CONNECT4FINALPROJECT_MINIMAXSTRATEGY_H
#include "AIStrategy.h"


class MinimaxStrategy : public AIStrategy {
    public:
    explicit MinimaxStrategy(int depth = 5, bool useAlphaBeta = true);
    ~MinimaxStrategy() override = default;

    int chooseMove(const Board &board, Piece piece) override;
    std::string name() const override;
    long long nodesVisited() const {return nodes_;}

private:
    int search(Board& board, int depth, int alpha, int beta, bool maximizing, Piece me);
    int evaluate(const Board& board, Piece me) const;

    int depth_;
    bool useAlphaBeta_;
    long long nodes_ = 0;
};


#endif //CONNECT4FINALPROJECT_MINIMAXSTRATEGY_H
