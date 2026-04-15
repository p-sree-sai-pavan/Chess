#include "Board.h"
#include <iostream>
using namespace std;

Board::Board() { init(); }

void Board::init() {
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            grid[r][c] = Piece();

    string back = "RNBQKBNR";

    for (int c = 0; c < 8; c++) {
        grid[0][c] = Piece(tolower(back[c]), false); // Black back row
        grid[1][c] = Piece('p', false);              // Black pawns
        grid[6][c] = Piece('P', true);               // White pawns
        grid[7][c] = Piece(back[c], true);           // White back row
    }
}

void Board::display() const {
    cout << "\n    a  b  c  d  e  f  g  h\n";
    cout << "   +--------------------------+\n";
    for (int r = 0; r < 8; r++) {
        cout << " " << (8 - r) << " | ";
        for (int c = 0; c < 8; c++)
            cout << grid[r][c].symbol << "  ";
        cout << "| " << (8 - r) << "\n";
    }
    cout << "   +--------------------------+\n";
    cout << "    a  b  c  d  e  f  g  h\n\n";
}

Piece& Board::at(int r, int c) { return grid[r][c]; }
const Piece& Board::at(int r, int c) const { return grid[r][c]; }