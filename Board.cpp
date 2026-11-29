//
// Created by hahnse on 11/5/2026.
//

#include "Board.h"
#include <ostream>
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


void Board::print(std::ostream& out) const {
    out << "\n 1 2 3 4 5 6 7\n";
    for (int r = ROWS - 1; r >= 0; --r) {      // top row first
        out << '|';
        for (int c = 0; c < COLS; ++c) {
            char ch = '.';
            if (grid_[r][c] == Piece::Red) ch = 'X';
            else if (grid_[r][c] == Piece::Yellow) ch = 'O';
            out << ch << '|';
        }
        out << '\n';
    }
    out << "---------------\n";
}

bool Board::checkWin(Piece p) const {
    // right, up, up-right, up-left
    const int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            for (const auto& d : dirs) {
                int count = 0;
                for (int k = 0; k < 4; ++k) {
                    int rr = r + d[0] * k;
                    int cc = c + d[1] * k;
                    if (rr < 0 || rr >= ROWS || cc < 0 || cc >= COLS) break;
                    if (grid_[rr][cc] != p) break;
                    ++count;
                }
                if (count == 4) return true;
            }
        }
    }
    return false;
}

bool Board::undoMove(int col) {
    if (col < 0 || col >= COLS || heights_[col] == 0) {
        return false;
    }
    --heights_[col];
    grid_[heights_[col]][col] = Piece::Empty;
    return true;
}