#include "Game.h"
#include <iostream>
using namespace std;

Game::Game() : whiteTurn(true) {}

void Game::start() {
    cout << "=== CHESS ===\n";
    cout << "Format: e2 e4  (from to)\n";
    cout << "Type 'quit' to exit\n";

    while (true) {
        board.display();
        cout << (whiteTurn ? "White" : "Black") << "'s turn: ";

        string input;
        getline(cin, input);

        if (input == "quit") {
            cout << "Game Over!\n";
            break;
        }

        int fr, fc, tr, tc;
        if (!parseInput(input, fr, fc, tr, tc)) {
            cout << "Invalid input! Use format: e2 e4\n";
            continue;
        }

        if (!isValidMove(fr, fc, tr, tc)) {
            cout << "Invalid move! Try again.\n";
            continue;
        }

        makeMove(fr, fc, tr, tc);

        if (!isKingAlive(!whiteTurn)) {
            board.display();
            cout << (whiteTurn ? "White" : "Black") << " wins! King captured!\n";
            break;
        }

        whiteTurn = !whiteTurn;
    }
}

bool Game::parseInput(const string& input, int& fr, int& fc, int& tr, int& tc) {
    if (input.size() < 5) return false;
    fc = input[0] - 'a';
    fr = 8 - (input[1] - '0');
    tc = input[3] - 'a';
    tr = 8 - (input[4] - '0');
    return (fr>=0 && fr<8 && fc>=0 && fc<8 && tr>=0 && tr<8 && tc>=0 && tc<8);
}

bool Game::pathClear(int fr, int fc, int tr, int tc) {
    int dr = (tr > fr) - (tr < fr);
    int dc = (tc > fc) - (tc < fc);
    int r = fr + dr, c = fc + dc;
    while (r != tr || c != tc) {
        if (!board.at(r, c).isEmpty()) return false;
        r += dr; c += dc;
    }
    return true;
}

bool Game::isValidMove(int fr, int fc, int tr, int tc) {
    Piece& from = board.at(fr, fc);
    Piece& to   = board.at(tr, tc);

    if (from.isEmpty()) return false;
    if (from.isWhite != whiteTurn) return false;
    if (!to.isEmpty() && to.isWhite == whiteTurn) return false;
    if (fr == tr && fc == tc) return false;

    char p = toupper(from.symbol);
    int dr = tr - fr, dc = tc - fc;

    if (p == 'P') {
        int dir = from.isWhite ? -1 : 1;
        int startRow = from.isWhite ? 6 : 1;
        if (dc == 0 && dr == dir && to.isEmpty()) return true;
        if (dc == 0 && fr == startRow && dr == 2*dir &&
            to.isEmpty() && board.at(fr+dir, fc).isEmpty()) return true;
        if (abs(dc) == 1 && dr == dir && !to.isEmpty()) return true;
        return false;
    }
    if (p == 'R') return (dr == 0 || dc == 0) && pathClear(fr, fc, tr, tc);
    if (p == 'N') return (abs(dr)==2 && abs(dc)==1) || (abs(dr)==1 && abs(dc)==2);
    if (p == 'B') return (abs(dr)==abs(dc)) && pathClear(fr, fc, tr, tc);
    if (p == 'Q') return ((dr==0 || dc==0) || abs(dr)==abs(dc)) && pathClear(fr, fc, tr, tc);
    if (p == 'K') return abs(dr) <= 1 && abs(dc) <= 1;

    return false;
}

bool Game::isKingAlive(bool white) {
    char king = white ? 'K' : 'k';
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (board.at(r, c).symbol == king) return true;
    return false;
}

void Game::makeMove(int fr, int fc, int tr, int tc) {
    board.at(tr, tc) = board.at(fr, fc);
    board.at(fr, fc) = Piece();
}