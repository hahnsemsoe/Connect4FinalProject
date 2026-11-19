//
// Created by hahnse on 11/18/2026.
//
#include "Game.h"
#include "Player.h"
#include "AIPlayer.h"
#include "RandomStrategy.h"
#include "test_util.h"
#include <memory>
#include <stdexcept>
#include <vector>

// A fake player that plays a fixed list of columns (0-indexed). This lets us test
// Game without typing input, and works because Game only depends on Player.
class ScriptedPlayer : public Player {
public:
    ScriptedPlayer(Piece piece, std::vector<int> moves)
        : Player(piece), moves_(std::move(moves)) {}

    int getMove(const Board&) override { return moves_.at(next_++); }
    std::string name() const override { return "Scripted"; }

private:
    std::vector<int> moves_;
    std::size_t next_ = 0;
};

static std::unique_ptr<Player> scripted(Piece p, std::vector<int> moves) {
    return std::unique_ptr<Player>(new ScriptedPlayer(p, std::move(moves)));
}

static void testPlayer1WinsHorizontally() {
    // P1: 0,1,2,3 on the bottom row. P2 stacks on top of 0,1,2.
    Game g(scripted(Piece::Red,    {0, 1, 2, 3}),
           scripted(Piece::Yellow, {0, 1, 2}));
    CHECK(g.play(false) == GameResult::Player1Win);
}

static void testPlayer2WinsVertically() {
    // P2 drops four in column 3; P1 scatters and never wins.
    Game g(scripted(Piece::Red,    {0, 0, 1, 6}),
           scripted(Piece::Yellow, {3, 3, 3, 3}));
    CHECK(g.play(false) == GameResult::Player2Win);
}

static void testFullGameEndsInDraw() {
    // A real 42-move game that fills the board with no four in a row.
    // P1 plays the even-numbered moves, P2 the odd-numbered ones.
    const std::vector<int> all = {1,6,6,4,3,4,5,1,1,4,5,6,4,2,4,4,5,0,3,6,2,
                                  3,3,3,3,2,2,6,0,1,0,5,2,5,6,0,0,0,1,2,5,1};
    std::vector<int> p1, p2;
    for (std::size_t i = 0; i < all.size(); ++i) (i % 2 == 0 ? p1 : p2).push_back(all[i]);

    Game g(scripted(Piece::Red, p1), scripted(Piece::Yellow, p2));
    CHECK(g.play(false) == GameResult::Draw);
}

static void testInvalidMoveThrows() {
    bool threw = false;
    try {
        Game g(scripted(Piece::Red, {99}), scripted(Piece::Yellow, {0}));
        g.play(false);
    } catch (const std::logic_error&) {
        threw = true;
    }
    CHECK(threw);
}

static void testRandomVsRandomAlwaysFinishes() {
    // 300 games with different seeds: none should throw, and results are valid.
    int finished = 0;
    for (unsigned seed = 0; seed < 300; ++seed) {
        Game g(std::unique_ptr<Player>(new AIPlayer(Piece::Red,
                   std::unique_ptr<AIStrategy>(new RandomStrategy(seed)))),
               std::unique_ptr<Player>(new AIPlayer(Piece::Yellow,
                   std::unique_ptr<AIStrategy>(new RandomStrategy(seed + 1000)))));
        GameResult r = g.play(false);
        if (r == GameResult::Player1Win || r == GameResult::Player2Win ||
            r == GameResult::Draw) ++finished;
    }
    CHECK(finished == 300);
}

int main() {
    RUN(testPlayer1WinsHorizontally);
    RUN(testPlayer2WinsVertically);
    RUN(testFullGameEndsInDraw);
    RUN(testInvalidMoveThrows);
    RUN(testRandomVsRandomAlwaysFinishes);
    return finishTests("test_game");
}
