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
    RandomStrategy rs;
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
    RandomStrategy rs;
    for (int i = 0; i < 100; ++i)
        CHECK(rs.chooseMove(b, Piece::Yellow) == 3);
}

static void testNeverPicksFullColumn() {
    Board b;
    for (int r = 0; r < Board::ROWS; ++r) b.dropPiece(0, Piece::Red);   // col 0 full
    RandomStrategy rs;
    for (int i = 0; i < 200; ++i)
        CHECK(rs.chooseMove(b, Piece::Yellow) != 0);
}


static void testUsesMoreThanOneColumn() {
    // A random player should not always pick the same column.
    Board b;
    RandomStrategy rs;
    std::vector<bool> seen(Board::COLS, false);
    for (int i = 0; i < 300; ++i) seen[rs.chooseMove(b, Piece::Red)] = true;
    int distinct = 0;
    for (bool s : seen) if (s) ++distinct;
    CHECK(distinct == Board::COLS);
}

static void testAIPlayerDelegatesToStrategy() {
    AIPlayer p(Piece::Yellow, new RandomStrategy());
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
    RUN(testUsesMoreThanOneColumn);
    RUN(testAIPlayerDelegatesToStrategy);
    return finishTests("test_random");
}
