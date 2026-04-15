#pragma once
#include "Piece.h"

class Board {
public:
    Piece grid[8][8];

    Board();
    void init();
    void display() const;
    Piece& at(int r, int c);
    const Piece& at(int r, int c) const;
};