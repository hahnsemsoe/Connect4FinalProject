#include "Board.h"
#include "MinimaxStrategy.h"
#include "TacticalStrategy.h"
#include "RandomStrategy.h"
#include "AIPlayer.h"
#include "Game.h"
#include "test_util.h"
#include <memory>
#include <random>
#include <vector>

typedef std::unique_ptr<Player> PlayerPtr;

static void stack(Board& b, int col, Piece p, int n) {
    for (int i = 0; i < n; ++i) b.dropPiece(col, p);
}

static PlayerPtr minimaxPlayer(Piece p, int depth) {
    return PlayerPtr(new AIPlayer(p, new MinimaxStrategy(depth, true)));
}
static PlayerPtr tacticalPlayer(Piece p) {
    return PlayerPtr(new AIPlayer(p, new TacticalStrategy()));
}
static PlayerPtr randomPlayer(Piece p, unsigned /*seed*/) {
    return PlayerPtr(new AIPlayer(p, new RandomStrategy()));
}

// A position where Red (to move) can force a win in two turns: Y . R R . . Y.
// Playing column 5 (index 4) makes an open three with both ends playable.
static Board doubleThreatBoard() {
    Board b;
    b.dropPiece(2, Piece::Red);
    b.dropPiece(0, Piece::Yellow);
    b.dropPiece(3, Piece::Red);
    b.dropPiece(6, Piece::Yellow);
    return b;
}

// A few positions with several pieces on the board, for comparing search variants.
static Board midGameBoard() {
    Board b;
    const int moves[] = {3, 3, 2, 4, 2, 2, 4, 1};
    Piece p = Piece::Red;
    for (int c : moves) {
        b.dropPiece(c, p);
        p = (p == Piece::Red) ? Piece::Yellow : Piece::Red;
    }
    return b;
}

static void testName() {
    CHECK(MinimaxStrategy(4, true).name() == "Minimax(d=4,AB)");
    CHECK(MinimaxStrategy(4, false).name() == "Minimax(d=4)");
}

static void testTakesImmediateWin() {
    Board b;
    for (int c = 0; c < 3; ++c) b.dropPiece(c, Piece::Red);       // R R R . . . .
    MinimaxStrategy m(3, true);
    CHECK(m.chooseMove(b, Piece::Red) == 3);

    Board v;
    stack(v, 5, Piece::Yellow, 3);
    CHECK(m.chooseMove(v, Piece::Yellow) == 5);
}

static void testBlocksOpponentWin() {
    Board b;
    stack(b, 1, Piece::Yellow, 3);
    MinimaxStrategy m(3, true);
    CHECK(m.chooseMove(b, Piece::Red) == 1);
}

static void testWinningBeatsBlocking() {
    Board b;
    stack(b, 0, Piece::Red, 3);
    stack(b, 1, Piece::Yellow, 3);
    MinimaxStrategy m(3, true);
    CHECK(m.chooseMove(b, Piece::Red) == 0);
    CHECK(m.chooseMove(b, Piece::Yellow) == 1);
}

static void testFindsForcedWinTwoTurnsAhead() {
    // Looking one move ahead is not enough here; the search has to see the double threat.
    Board b = doubleThreatBoard();
    MinimaxStrategy m(3, true);
    CHECK(m.chooseMove(b, Piece::Red) == 4);
}

static void testAvoidsSettingUpOpponentWin() {
    // Same position as the Tactical test: playing the center column would let Yellow win on top.
    Board b;
    b.dropPiece(0, Piece::Red);    b.dropPiece(0, Piece::Yellow);
    b.dropPiece(1, Piece::Yellow); b.dropPiece(1, Piece::Yellow);
    b.dropPiece(2, Piece::Red);    b.dropPiece(2, Piece::Yellow);
    MinimaxStrategy m(4, true);
    CHECK(m.chooseMove(b, Piece::Red) != 3);
}

static void testAlphaBetaMatchesPlainMinimax() {
    // Pruning must never change the answer, only the amount of work.
    Board positions[3] = { Board(), midGameBoard(), doubleThreatBoard() };
    Piece toMove[3] = { Piece::Red, Piece::Red, Piece::Red };
    for (int i = 0; i < 3; ++i) {
        MinimaxStrategy plain(5, false), pruned(5, true);
        int a = plain.chooseMove(positions[i], toMove[i]);
        int b = pruned.chooseMove(positions[i], toMove[i]);
        CHECK(a == b);
        CHECK(pruned.nodesVisited() < plain.nodesVisited());
    }
}

static void testNodeCountGrowsWithDepth() {
    Board b = midGameBoard();
    long long previous = 0;
    for (int depth = 1; depth <= 5; ++depth) {
        MinimaxStrategy m(depth, true);
        m.chooseMove(b, Piece::Red);
        CHECK(m.nodesVisited() > previous);
        previous = m.nodesVisited();
    }
}

static void testNeverChoosesFullColumn() {
    Board b;
    stack(b, 3, Piece::Red, Board::ROWS);
    MinimaxStrategy m(4, true);
    int c = m.chooseMove(b, Piece::Yellow);
    CHECK(c >= 0 && c < Board::COLS && c != 3);
}

static void testFullBoardReturnsMinusOne() {
    Board b;
    for (int c = 0; c < Board::COLS; ++c)
        for (int r = 0; r < Board::ROWS; ++r)
            b.dropPiece(c, ((c / 2 + r) % 2 == 0) ? Piece::Red : Piece::Yellow);
    MinimaxStrategy m(3, true);
    CHECK(m.chooseMove(b, Piece::Red) == -1);
}

static void testDoesNotChangeBoard() {
    Board b = midGameBoard();
    MinimaxStrategy m(4, true);
    m.chooseMove(b, Piece::Red);
    // Same board as a fresh copy of the same moves?
    Board expected = midGameBoard();
    bool same = true;
    for (int r = 0; r < Board::ROWS; ++r)
        for (int c = 0; c < Board::COLS; ++c)
            if (b.at(r, c) != expected.at(r, c)) same = false;
    CHECK(same);
}

static void testTinyDepthStillWorks() {
    Board b;
    MinimaxStrategy m(0, true);                       // depth below 1 is raised to 1
    int c = m.chooseMove(b, Piece::Red);
    CHECK(c >= 0 && c < Board::COLS);
}


// ---- Exact reference solver for endgame positions (used to check Minimax is truly optimal) ----
static Piece otherOf(Piece p) { return p == Piece::Red ? Piece::Yellow : Piece::Red; }

// Value of the position for the player to move: +1 forced win, 0 draw, -1 forced loss.
static int exactValue(Board& b, Piece toMove);

// Value for `mover` after they drop into `col`.
static int valueOfMove(Board& b, int col, Piece mover) {
    b.dropPiece(col, mover);
    int v;
    if (b.checkWin(mover)) v = 1;
    else if (b.isFull()) v = 0;
    else v = -exactValue(b, otherOf(mover));
    b.undoMove(col);
    return v;
}

static int exactValue(Board& b, Piece toMove) {
    int best = -1;
    for (int c = 0; c < Board::COLS; ++c) {
        if (b.isColumnFull(c)) continue;
        int v = valueOfMove(b, c, toMove);
        if (v > best) best = v;
        if (best == 1) break;
    }
    return best;
}

static void testPlaysOptimallyInEndgames() {
    // Play random games to 34-37 moves (5-8 empty cells), then compare Minimax's choice with
    // the exact answer. With this few cells left the search reaches the end of the game, so
    // the heuristic is never used and the win/loss scoring is tested on its own.
    int checked = 0, decisive = 0, optimal = 0;
    for (unsigned seed = 0; seed < 300; ++seed) {
        // Build a position by playing random moves that never win the game, so play
        // continues until the board is nearly full.
        Board b;
        std::mt19937 rng(seed);
        int plies = 34 + static_cast<int>(seed % 4);
        Piece p = Piece::Red;
        bool stuck = false;
        for (int i = 0; i < plies && !stuck; ++i) {
            std::vector<int> cols;
            for (int c = 0; c < Board::COLS; ++c) {
                if (b.isColumnFull(c)) continue;
                b.dropPiece(c, p);
                bool wins = b.checkWin(p);
                b.undoMove(c);
                if (!wins) cols.push_back(c);
            }
            if (cols.empty()) { stuck = true; break; }
            std::uniform_int_distribution<std::size_t> pick(0, cols.size() - 1);
            b.dropPiece(cols[pick(rng)], p);
            p = otherOf(p);
        }
        if (stuck || b.isFull()) continue;

        Board work = b;
        int best = exactValue(work, p);
        MinimaxStrategy m(10, true);
        int choice = m.chooseMove(b, p);
        Board work2 = b;
        int chosenValue = valueOfMove(work2, choice, p);

        ++checked;
        if (best != 0) ++decisive;
        if (chosenValue == best) ++optimal;
    }
    std::cout << "  Endgame positions checked: " << checked << ", decisive (win/loss): "
              << decisive << ", Minimax optimal: " << optimal << "\n";
    CHECK(checked >= 100);
    CHECK(decisive >= 20);            // make sure the test really contains wins and losses
    CHECK(optimal == checked);
}

static void testBeatsRandom() {
    int wins = 0;
    const int games = 30;
    for (unsigned seed = 0; seed < games; ++seed) {
        Game g(randomPlayer(Piece::Red, seed), minimaxPlayer(Piece::Yellow, 3));
        if (g.play(false) == GameResult::Player2Win) ++wins;
    }
    std::cout << "  Minimax (2nd player, depth 3) beat Random in " << wins << "/" << games << " games\n";
    CHECK(wins >= 27);
}

static void testDoesNotLoseToTactical() {
    // Tactical is deterministic and so is Minimax, so these two games are repeatable.
    Game first(minimaxPlayer(Piece::Red, 4), tacticalPlayer(Piece::Yellow));
    GameResult r1 = first.play(false);
    Game second(tacticalPlayer(Piece::Red), minimaxPlayer(Piece::Yellow, 4));
    GameResult r2 = second.play(false);
    std::cout << "  Minimax(d=4) as first player: "
              << (r1 == GameResult::Player1Win ? "win" : r1 == GameResult::Draw ? "draw" : "LOSS")
              << ", as second player: "
              << (r2 == GameResult::Player2Win ? "win" : r2 == GameResult::Draw ? "draw" : "LOSS") << "\n";
    CHECK(r1 != GameResult::Player2Win);
    CHECK(r2 != GameResult::Player1Win);
}

int main() {
    RUN(testName);
    RUN(testTakesImmediateWin);
    RUN(testBlocksOpponentWin);
    RUN(testWinningBeatsBlocking);
    RUN(testFindsForcedWinTwoTurnsAhead);
    RUN(testAvoidsSettingUpOpponentWin);
    RUN(testAlphaBetaMatchesPlainMinimax);
    RUN(testNodeCountGrowsWithDepth);
    RUN(testNeverChoosesFullColumn);
    RUN(testFullBoardReturnsMinusOne);
    RUN(testDoesNotChangeBoard);
    RUN(testTinyDepthStillWorks);
    RUN(testPlaysOptimallyInEndgames);
    RUN(testBeatsRandom);
    RUN(testDoesNotLoseToTactical);
    return finishTests("test_minimax");
}
