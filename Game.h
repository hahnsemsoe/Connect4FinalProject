//
// Created by hahnse on 11/5/2026.
//

#ifndef CONNECT4FINALPROJECT_GAME_H
#define CONNECT4FINALPROJECT_GAME_H

#include <memory>
#include "Player.h"

enum class GameResult {Player1Win, Player2Win, Draw};

class Game {
    public:
    Game(std::unique_ptr<Player> p1, std::unique_ptr<Player> p2);
    GameResult play(bool shouldPrint = true);
private:
    Board board;
    std::unique_ptr<Player> players_;
};


#endif //CONNECT4FINALPROJECT_GAME_H
