#pragma once
#include "Board.h"
#include <string>

class Game {
public:
    Board board;
    bool whiteTurn;

    Game();
    void start();

private:
    bool parseInput(const string& input, int& fr, int& fc, int& tr, int& tc);
    bool isValidMove(int fr, int fc, int tr, int tc);
    bool pathClear(int fr, int fc, int tr, int tc);
    bool isKingAlive(bool white);
    void makeMove(int fr, int fc, int tr, int tc);
};