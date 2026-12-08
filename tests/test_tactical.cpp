//
// Created by mangaranm on 12/7/2026.
//
#include "Board.h"
#include "TacticalStrategy.h"
#include "RandomStrategy.h"
#include "AIPlayer.h"
#include "Game.h"
#include "test_util.h"
#include <memory>

static void stack(Board& b, int col, Piece p, int n) {
    for (int i = 0; i < n; ++i) b.dropPiece(col, p);
}

static void testPrefersCenterOnEmptyBoard() {
    Board b;
    TacticalStrategy t;
    CHECK(t.chooseMove(b, Piece::Red) == 3);
}

static void testTakesHorizontalWin() {
    Board b;
    for (int c = 0; c < 3; ++c) b.dropPiece(c, Piece::Red);   // R R R . . . .
    TacticalStrategy t;
    CHECK(t.chooseMove(b, Piece::Red) == 3);
}

static void testTakesVerticalWin() {
    Board b;
    stack(b, 5, Piece::Yellow, 3);
    TacticalStrategy t;
    CHECK(t.chooseMove(b, Piece::Yellow) == 5);
}

static void testBlocksOpponentWin() {
    Board b;
    stack(b, 1, Piece::Yellow, 3);                            // Yellow threatens col 1
    TacticalStrategy t;
    CHECK(t.chooseMove(b, Piece::Red) == 1);
}

static void testBlocksHorizontalThreat() {
    Board b;
    for (int c = 2; c < 5; ++c) b.dropPiece(c, Piece::Yellow);   // . . Y Y Y . .
    TacticalStrategy t;
    int move = t.chooseMove(b, Piece::Red);
    CHECK(move == 1 || move == 5);                            // either end blocks one side
}

static void testWinningBeatsBlocking() {
    // Red can win in col 0 and Yellow can win in col 1. Winning must come first.
    Board b;
    stack(b, 0, Piece::Red, 3);
    stack(b, 1, Piece::Yellow, 3);
    TacticalStrategy t;
    CHECK(t.chooseMove(b, Piece::Red) == 0);
    CHECK(t.chooseMove(b, Piece::Yellow) == 1);
}

static void testAvoidsSettingUpOpponentWin() {
    // Yellow has Y Y Y on row 1 (cols 0-2); the winning cell (1,3) is not playable yet.
    // Playing col 3 would put a Red piece at (0,3) and let Yellow win on top.
    Board b;
    b.dropPiece(0, Piece::Red);    b.dropPiece(0, Piece::Yellow);
    b.dropPiece(1, Piece::Yellow); b.dropPiece(1, Piece::Yellow);
    b.dropPiece(2, Piece::Red);    b.dropPiece(2, Piece::Yellow);
    TacticalStrategy t;
    CHECK(t.chooseMove(b, Piece::Red) != 3);
}

static void testNeverChoosesFullColumn() {
    Board b;
    stack(b, 3, Piece::Red, Board::ROWS);                     // center column full
    TacticalStrategy t;
    int c = t.chooseMove(b, Piece::Yellow);
    CHECK(c >= 0 && c < Board::COLS && c != 3);
}

static void testOnlyOpenColumn() {
    Board b;
    for (int c = 0; c < Board::COLS; ++c) {
        if (c == 6) continue;
        // alternate colors so no accidental win blocks the setup
        for (int r = 0; r < Board::ROWS; ++r)
            b.dropPiece(c, ((c / 2 + r) % 2 == 0) ? Piece::Red : Piece::Yellow);
    }
    TacticalStrategy t;
    CHECK(t.chooseMove(b, Piece::Red) == 6);
}

static void testDoesNotChangeBoard() {
    Board b;
    stack(b, 3, Piece::Red, 2);
    TacticalStrategy t;
    t.chooseMove(b, Piece::Yellow);
    CHECK(b.at(0, 3) == Piece::Red);
    CHECK(b.at(1, 3) == Piece::Red);
    CHECK(b.at(2, 3) == Piece::Empty);                        // board is const to the AI
}

static void testBeatsRandomMostOfTheTime() {
    // Fixed seeds make this repeatable. Tactical moves second, which is the harder seat.
    int tacticalWins = 0;
    const int games = 200;
    for (unsigned seed = 0; seed < games; ++seed) {
        Game g(std::unique_ptr<Player>(new AIPlayer(Piece::Red,
                   new RandomStrategy())),
               std::unique_ptr<Player>(new AIPlayer(Piece::Yellow,
                   new TacticalStrategy())));
        if (g.play(false) == GameResult::Player2Win) ++tacticalWins;
    }
    std::cout << "  Tactical (2nd player) beat Random in " << tacticalWins << "/" << games << " games\n";
    CHECK(tacticalWins >= 180);                               // 90% or better
}

int main() {
    RUN(testPrefersCenterOnEmptyBoard);
    RUN(testTakesHorizontalWin);
    RUN(testTakesVerticalWin);
    RUN(testBlocksOpponentWin);
    RUN(testBlocksHorizontalThreat);
    RUN(testWinningBeatsBlocking);
    RUN(testAvoidsSettingUpOpponentWin);
    RUN(testNeverChoosesFullColumn);
    RUN(testOnlyOpenColumn);
    RUN(testDoesNotChangeBoard);
    RUN(testBeatsRandomMostOfTheTime);
    return finishTests("test_tactical");
}
