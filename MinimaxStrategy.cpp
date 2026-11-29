//
// Created by mangaranm on 11/6/2026.
//

#include "MinimaxStrategy.h"
#include <algorithm>
#include <limits>

namespace {

const int WIN_SCORE = 1000000;
const int INF = std::numeric_limits<int>::max();

// Center first. Good moves get searched early, which makes alpha-beta prune far more.
const int MOVE_ORDER[Board::COLS] = {3, 2, 4, 1, 5, 0, 6};

Piece otherPiece(Piece p) {
    return p == Piece::Red ? Piece::Yellow : Piece::Red;
}

// Score one window of four cells from the point of view of the player being evaluated.
int scoreWindow(int mine, int theirs, int empty) {
    if (mine > 0 && theirs > 0) return 0;          // blocked for both sides
    if (mine == 3 && empty == 1) return 50;
    if (mine == 2 && empty == 2) return 10;
    if (theirs == 3 && empty == 1) return -80;     // an opponent threat matters more
    if (theirs == 2 && empty == 2) return -10;
    return 0;
}

} // namespace

MinimaxStrategy::MinimaxStrategy(int depth, bool useAlphaBeta)
    : depth_(std::max(1, depth)), useAlphaBeta_(useAlphaBeta) {}

std::string MinimaxStrategy::name() const {
    return "Minimax(d=" + std::to_string(depth_) + (useAlphaBeta_ ? ",AB)" : ")");
}

int MinimaxStrategy::chooseMove(const Board& board, Piece piece) {
    nodes_ = 0;
    Board work = board;          // search drops and undoes pieces, so work on a copy
    int bestCol = -1;
    int bestScore = -INF;

    for (int c : MOVE_ORDER) {
        if (work.isColumnFull(c)) continue;

        work.dropPiece(c, piece);
        int score;
        if (work.checkWin(piece)) {
            score = WIN_SCORE + depth_;                       // immediate win
        } else {
            score = search(work, depth_ - 1, -INF, INF, false, piece);
        }
        work.undoMove(c);

        if (score > bestScore) {      // strict '>' keeps the more central column on ties
            bestScore = score;
            bestCol = c;
        }
    }
    return bestCol;               // -1 only if the board is full
}

int MinimaxStrategy::search(Board& board, int depth, int alpha, int beta,
                            bool maximizing, Piece me) {
    ++nodes_;
    if (board.isFull()) return 0;                             // draw
    if (depth == 0) return evaluate(board, me);

    const Piece mover = maximizing ? me : otherPiece(me);
    int best = maximizing ? -INF : INF;

    for (int c : MOVE_ORDER) {
        if (board.isColumnFull(c)) continue;

        board.dropPiece(c, mover);
        int score;
        if (board.checkWin(mover)) {
            // Sooner wins score higher, later losses score less badly.
            score = maximizing ? (WIN_SCORE + depth) : -(WIN_SCORE + depth);
        } else {
            score = search(board, depth - 1, alpha, beta, !maximizing, me);
        }
        board.undoMove(c);

        if (maximizing) {
            best = std::max(best, score);
            alpha = std::max(alpha, best);
        } else {
            best = std::min(best, score);
            beta = std::min(beta, best);
        }
        if (useAlphaBeta_ && alpha >= beta) break;            // prune the remaining columns
    }
    return best;
}

int MinimaxStrategy::evaluate(const Board& board, Piece me) const {
    const Piece opp = otherPiece(me);
    int score = 0;

    // Center column is part of the most possible lines.
    for (int r = 0; r < Board::ROWS; ++r) {
        if (board.at(r, Board::COLS / 2) == me) score += 3;
    }

    // Every window of four cells in the four directions.
    const int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    for (int r = 0; r < Board::ROWS; ++r) {
        for (int c = 0; c < Board::COLS; ++c) {
            for (const auto& d : dirs) {
                int mine = 0, theirs = 0, empty = 0;
                bool inBounds = true;
                for (int k = 0; k < 4; ++k) {
                    int rr = r + d[0] * k;
                    int cc = c + d[1] * k;
                    if (rr < 0 || rr >= Board::ROWS || cc < 0 || cc >= Board::COLS) {
                        inBounds = false;
                        break;
                    }
                    Piece p = board.at(rr, cc);
                    if (p == me) ++mine;
                    else if (p == opp) ++theirs;
                    else ++empty;
                }
                if (inBounds) score += scoreWindow(mine, theirs, empty);
            }
        }
    }
    return score;
}
