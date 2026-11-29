//
// Created by mangaranm on 11/6/2026.
//

#include "TacticalStrategy.h"

Piece TacticalStrategy::otherPiece(Piece p) {
    return p == Piece::Red ? Piece::Yellow : Piece::Red;
}

bool TacticalStrategy::winsImmediately(const Board& board, int col, Piece p) {
    Board copy = board;
    return copy.dropPiece(col, p) && copy.checkWin(p);
}

bool TacticalStrategy::givesOpponentWin(const Board& board, int col, Piece me) {
    Board copy = board;
    if (!copy.dropPiece(col, me)) return false;
    return winsImmediately(copy, col, otherPiece(me));   // false if column is now full
}

int TacticalStrategy::chooseMove(const Board& board, Piece piece) {
    const Piece opp = otherPiece(piece);

    // 1. Play winning move.
    for (int c : COLUMN_ORDER) {
        if (!board.isColumnFull(c) && winsImmediately(board, c, piece)) {
            return c;
        }
    }

    // 2. Block the opponent's winning move.
    for (int c : COLUMN_ORDER) {
        if (!board.isColumnFull(c) && winsImmediately(board, c, opp)) {
            return c;
        }
    }

    // 3. Move that won't set up the opponent's win directly above.
    for (int c : COLUMN_ORDER) {
        if (!board.isColumnFull(c) && !givesOpponentWin(board, c, piece)) {
            return c;
        }
    }

    // 4. Every move is bad; just take the most central open column.
    for (int c : COLUMN_ORDER) {
        if (!board.isColumnFull(c)) {
            return c;
        }
    }

    // Board is full, game shouldn't ask for a move but works as safeguard
    return -1;
}

std::string TacticalStrategy::name() const {
    return "Tactical";
}