//
// Created by hahnse on 11/18/2026.
//
#include "Board.h"
#include "test_util.h"

// Drop `n` pieces of colour p into one column.
static void stack(Board& b, int col, Piece p, int n) {
    for (int i = 0; i < n; ++i) b.dropPiece(col, p);
}

static void testNewBoardIsEmpty() {
    Board b;
    for (int r = 0; r < Board::ROWS; ++r)
        for (int c = 0; c < Board::COLS; ++c)
            CHECK(b.at(r, c) == Piece::Empty);
    CHECK(!b.isFull());
    CHECK(!b.checkWin(Piece::Red));
    CHECK(!b.checkWin(Piece::Yellow));
}

static void testStacking() {
    Board b;
    CHECK(b.dropPiece(3, Piece::Red));
    CHECK(b.dropPiece(3, Piece::Yellow));
    CHECK(b.at(0, 3) == Piece::Red);        // first piece lands on the bottom
    CHECK(b.at(1, 3) == Piece::Yellow);     // second stacks on top
    CHECK(b.at(2, 3) == Piece::Empty);
}

static void testColumnLimits() {
    Board b;
    stack(b, 0, Piece::Red, Board::ROWS);
    CHECK(b.isColumnFull(0));
    CHECK(!b.isColumnFull(1));
    CHECK(!b.dropPiece(0, Piece::Yellow));          // full column rejected
    CHECK(!b.dropPiece(-1, Piece::Red));            // out of range rejected
    CHECK(!b.dropPiece(Board::COLS, Piece::Red));
}

static void testReset() {
    Board b;
    stack(b, 2, Piece::Red, 4);
    b.reset();
    CHECK(b.at(0, 2) == Piece::Empty);
    CHECK(!b.checkWin(Piece::Red));
    CHECK(b.dropPiece(2, Piece::Yellow));
    CHECK(b.at(0, 2) == Piece::Yellow);             // heights_ was reset too
}

static void testHorizontalWin() {
    Board b;
    for (int c = 0; c < 4; ++c) b.dropPiece(c, Piece::Red);
    CHECK(b.checkWin(Piece::Red));
    CHECK(!b.checkWin(Piece::Yellow));
}

static void testHorizontalWinAtRightEdge() {
    Board b;
    for (int c = 3; c < 7; ++c) b.dropPiece(c, Piece::Yellow);
    CHECK(b.checkWin(Piece::Yellow));
}

static void testVerticalWin() {
    Board b;
    stack(b, 2, Piece::Yellow, 4);
    CHECK(b.checkWin(Piece::Yellow));
    CHECK(!b.checkWin(Piece::Red));
}

static void testDiagonalUpRight() {
    // Red at (row,col): (0,0) (1,1) (2,2) (3,3)
    Board b;
    b.dropPiece(0, Piece::Red);
    b.dropPiece(1, Piece::Yellow); b.dropPiece(1, Piece::Red);
    stack(b, 2, Piece::Yellow, 2); b.dropPiece(2, Piece::Red);
    stack(b, 3, Piece::Yellow, 3); b.dropPiece(3, Piece::Red);
    CHECK(b.checkWin(Piece::Red));
}

static void testDiagonalUpLeft() {
    // Mirror image: Red at (0,6) (1,5) (2,4) (3,3)
    Board b;
    b.dropPiece(6, Piece::Red);
    b.dropPiece(5, Piece::Yellow); b.dropPiece(5, Piece::Red);
    stack(b, 4, Piece::Yellow, 2); b.dropPiece(4, Piece::Red);
    stack(b, 3, Piece::Yellow, 3); b.dropPiece(3, Piece::Red);
    CHECK(b.checkWin(Piece::Red));
}

static void testNoFalseWin() {
    Board b;
    for (int c = 0; c < 3; ++c) b.dropPiece(c, Piece::Red);   // only three in a row
    CHECK(!b.checkWin(Piece::Red));

    Board mixed;                                              // R R Y R: broken line
    mixed.dropPiece(0, Piece::Red);
    mixed.dropPiece(1, Piece::Red);
    mixed.dropPiece(2, Piece::Yellow);
    mixed.dropPiece(3, Piece::Red);
    CHECK(!mixed.checkWin(Piece::Red));
}

static void testDraw() {
    // Fill every column bottom to top with a pattern that has no four in a row.
    Board b;
    for (int c = 0; c < Board::COLS; ++c)
        for (int r = 0; r < Board::ROWS; ++r)
            b.dropPiece(c, ((c / 2 + r) % 2 == 0) ? Piece::Red : Piece::Yellow);
    CHECK(b.isFull());
    CHECK(!b.checkWin(Piece::Red));
    CHECK(!b.checkWin(Piece::Yellow));
}

int main() {
    RUN(testNewBoardIsEmpty);
    RUN(testStacking);
    RUN(testColumnLimits);
    RUN(testReset);
    RUN(testHorizontalWin);
    RUN(testHorizontalWinAtRightEdge);
    RUN(testVerticalWin);
    RUN(testDiagonalUpRight);
    RUN(testDiagonalUpLeft);
    RUN(testNoFalseWin);
    RUN(testDraw);
    return finishTests("test_board");
}
