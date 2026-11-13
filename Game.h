#ifndef CONNECT4FINALPROJECT_GAME_H
#define CONNECT4FINALPROJECT_GAME_H

#include <memory>
#include "Player.h"

#include "Board.h"
#include "Player.h"
#include <memory>

enum class GameResult {Player1Win, Player2Win, Draw};

class Game {
    public:
    Game(std::unique_ptr<Player> p1, std::unique_ptr<Player> p2);
    GameResult play(bool shouldPrint = true);
private:
    Board board;
    std::unique_ptr<Player> players_;
public:
    Game(std::unique_ptr<Player> p1, std::unique_ptr<Player> p2);
    GameResult play(bool verbose = true);

private:
    Board board_;
    std::unique_ptr<Player> players_[2];
};

#endif //CONNECT4FINALPROJECT_GAME_H