//
// Created by hahnse on 11/18/2026.
//
#include "Board.h"
#include "RandomStrategy.h"
#include "AIPlayer.h"
#include "test_util.h"
#include <memory>
#include <vector>

static void testAlwaysInRange() {
    Board b;
    RandomStrategy rs(42);
    for (int i = 0; i < 200; ++i) {
        int c = rs.chooseMove(b, Piece::Red);
        CHECK(c >= 0 && c < Board::COLS);
    }
}

static void testOnlyOpenColumnIsChosen() {
    // Fill every column except column index 3.
    Board b;
    for (int c = 0; c < Board::COLS; ++c) {
        if (c == 3) continue;
        for (int r = 0; r < Board::ROWS; ++r) b.dropPiece(c, Piece::Red);
    }
    RandomStrategy rs(7);
    for (int i = 0; i < 100; ++i)
        CHECK(rs.chooseMove(b, Piece::Yellow) == 3);
}

static void testNeverPicksFullColumn() {
    Board b;
    for (int r = 0; r < Board::ROWS; ++r) b.dropPiece(0, Piece::Red);   // col 0 full
    RandomStrategy rs(99);
    for (int i = 0; i < 200; ++i)
        CHECK(rs.chooseMove(b, Piece::Yellow) != 0);
}

static void testSameSeedSameMoves() {
    Board b;
    RandomStrategy a(123), c(123);
    for (int i = 0; i < 50; ++i)
        CHECK(a.chooseMove(b, Piece::Red) == c.chooseMove(b, Piece::Red));
}

static void testUsesMoreThanOneColumn() {
    // A random player should not always pick the same column.
    Board b;
    RandomStrategy rs(5);
    std::vector<bool> seen(Board::COLS, false);
    for (int i = 0; i < 300; ++i) seen[rs.chooseMove(b, Piece::Red)] = true;
    int distinct = 0;
    for (bool s : seen) if (s) ++distinct;
    CHECK(distinct == Board::COLS);
}

static void testAIPlayerDelegatesToStrategy() {
    AIPlayer p(Piece::Yellow, std::make_unique<RandomStrategy>(1));
    Board b;
    int c = p.getMove(b);
    CHECK(c >= 0 && c < Board::COLS);
    CHECK(p.piece() == Piece::Yellow);
    CHECK(p.name() == "AI (Random)");
}

int main() {
    RUN(testAlwaysInRange);
    RUN(testOnlyOpenColumnIsChosen);
    RUN(testNeverPicksFullColumn);
    RUN(testSameSeedSameMoves);
    RUN(testUsesMoreThanOneColumn);
    RUN(testAIPlayerDelegatesToStrategy);
    return finishTests("test_random");
}
