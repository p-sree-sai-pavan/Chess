#pragma once
#include <iostream>
using namespace std;

class Piece {
public:
    char symbol;   // Uppercase = White, Lowercase = Black, '.' = Empty
    bool isWhite;

    Piece() : symbol('.'), isWhite(false) {}
    Piece(char s, bool white) : symbol(s), isWhite(white) {}

    bool isEmpty() const { return symbol == '.'; }
};