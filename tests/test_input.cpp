//
// Created by mangaranm on 12/7/2026.
//
#include "Board.h"
#include "HumanPlayer.h"
#include "test_util.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

// Feeds `input` to std::cin and captures std::cout while HumanPlayer::getMove runs.
struct MoveResult {
    int column = -99;
    bool threw = false;
    std::string output;
};

static MoveResult runGetMove(const std::string& input, const Board& board) {
    MoveResult result;
    std::istringstream fakeInput(input);
    std::ostringstream captured;
    std::streambuf* oldIn = std::cin.rdbuf(fakeInput.rdbuf());
    std::streambuf* oldOut = std::cout.rdbuf(captured.rdbuf());
    try {
        HumanPlayer player(Piece::Red);
        result.column = player.getMove(board);
    } catch (const std::runtime_error&) {
        result.threw = true;
    }
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
    std::cin.clear();
    result.output = captured.str();
    return result;
}

static bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

static void testValidInput() {
    Board b;
    MoveResult r = runGetMove("4\n", b);
    CHECK(!r.threw);
    CHECK(r.column == 3);                     // typed 1-7, board uses 0-6
}

static void testBoundaryColumns() {
    Board b;
    CHECK(runGetMove("1\n", b).column == 0);  // first column
    CHECK(runGetMove("7\n", b).column == 6);  // last column
}

static void testLettersAreRejected() {
    Board b;
    MoveResult r = runGetMove("abc\n5\n", b);
    CHECK(r.column == 4);                     // recovers and accepts the next number
    CHECK(contains(r.output, "Invalid input"));
}

static void testOutOfRangeIsRejected() {
    Board b;
    MoveResult r = runGetMove("0\n8\n-3\n2\n", b);
    CHECK(r.column == 1);
    CHECK(contains(r.output, "Invalid column"));
}

static void testFullColumnIsRejected() {
    Board b;
    for (int i = 0; i < Board::ROWS; ++i) b.dropPiece(0, Piece::Yellow);   // column 1 full
    MoveResult r = runGetMove("1\n3\n", b);
    CHECK(r.column == 2);                     // skipped the full column
    CHECK(contains(r.output, "full"));
}

static void testClosedInputThrows() {
    Board b;
    CHECK(runGetMove("", b).threw);           // no input at all
    CHECK(runGetMove("abc\n", b).threw);      // bad input, then input ends
}

int main() {
    RUN(testValidInput);
    RUN(testBoundaryColumns);
    RUN(testLettersAreRejected);
    RUN(testOutOfRangeIsRejected);
    RUN(testFullColumnIsRejected);
    RUN(testClosedInputThrows);
    return finishTests("test_human");
}
