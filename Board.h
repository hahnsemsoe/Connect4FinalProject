//
// Created by hahnse on 11/5/2026.
//

#ifndef CONNECT4FINALPROJECT_BOARD_H
#define CONNECT4FINALPROJECT_BOARD_H
#include <array>
#include <iosfwd>
//test
enum class Piece {Empty, Red, Yellow};

class Board {
public:
    static constexpr int ROWS = 6;
    static constexpr int COLS = 7;

    Board();

    void reset();
    bool dropPiece(int col, Piece p);
    bool isColumnFull(int col) const;
    bool checkWin(Piece p) const;
    Piece at(int row, int col) const;

    bool isFull() const;

    void print(std::ostream& out) const;

    bool undoMove(int col);

private:
    std::array<std::array<Piece, COLS>, ROWS> grid_{};
    std::array<int, COLS> heights_{};


};


#endif //CONNECT4FINALPROJECT_BOARD_H
