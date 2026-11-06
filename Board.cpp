//
// Created by hahnse on 11/5/2026.
//

#include "Board.h"
//Test
Board::Board() {reset();}

void Board::reset() {
    for (auto& row : grid_) {
        row.fill(Piece::Empty);
    }
    heights_.fill(0);
}

bool Board::isColumnFull(int col) const {
    return heights_[col] >= ROWS;
}

bool Board::dropPiece(int col, Piece p) {
    if (col < 0 || col >= COLS || isColumnFull(col)) {
        return false;
    }
    grid_[heights_[col]][col] = p;
    ++heights_[col];
    return true;
}

Piece Board::at(int row, int col) const {
    return grid_[row][col];
}

bool Board::isFull() const {
    for (int c = 0; c < COLS; ++c) {
        if (!isColumnFull(c)) {
            return false;
        }
    }
    return true;
}

