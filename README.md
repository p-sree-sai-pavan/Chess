# Chess Game (C++17)

A terminal-based two-player chess game written in modern C++. The game supports core piece movement rules and turn-based play in algebraic coordinate input format (`e2 e4`).

## Project Status

This project is functional for local two-player play in the terminal and suitable as a learning/reference implementation.

It is **not a full FIDE-rules chess engine** yet. See [Implemented Rules](#implemented-rules) and [Known Limitations](#known-limitations).

## Features

- 8x8 board initialization with standard starting positions
- Turn-based white/black gameplay
- Input format parsing (`from to`, example: `e2 e4`)
- Move validation for:
  - Pawn (single/double push, diagonal capture)
  - Rook
  - Knight
  - Bishop
  - Queen
  - King (single-square move)
- Path blocking validation for sliding pieces (rook/bishop/queen)
- Board rendering with coordinates
- Win condition by king capture

## Repository Structure

- `main.cpp`: Program entry point
- `Game.h` / `Game.cpp`: Game loop, input parsing, move validation, turn handling
- `Board.h` / `Board.cpp`: Board state, initialization, rendering
- `Piece.h`: Piece representation
- `makefile`: Build script

## Requirements

- C++17 compatible compiler (`g++` recommended)
- `make` (GNU Make)
- Terminal/shell environment

## Build

### Linux / WSL / macOS

```bash
make -f makefile
```

### Windows (MinGW/MSYS2 or similar)

```bash
mingw32-make -f makefile
```

The build creates an executable named `chess` in the project root.

## Run

### Linux / WSL / macOS

```bash
./chess
```

### Windows

```powershell
.\chess.exe
```

> Note: Depending on your toolchain, the output may be `chess` or `chess.exe`.

## Gameplay

1. Start the executable.
2. Enter moves in the form: `e2 e4`
3. Type `quit` to end the game.

Example session:

```text
=== CHESS ===
Format: e2 e4  (from to)
Type 'quit' to exit
White's turn: e2 e4
Black's turn: e7 e5
```

## Implemented Rules

- Alternating turns enforced
- Cannot move from an empty square
- Cannot move opponent's pieces
- Cannot capture your own pieces
- Movement pattern checks per piece type
- Sliding piece path collision checks
- Pawn:
  - Single-step forward move
  - Two-step move from starting rank
  - Diagonal capture

## Known Limitations

The following chess rules/behaviors are currently not implemented:

- Check and checkmate detection
- Stalemate / draw rules (threefold repetition, 50-move rule, insufficient material)
- Castling
- En passant
- Pawn promotion
- Move history / undo
- PGN/FEN support
- AI opponent

The game currently ends when a king is captured (instead of checkmate).

## Development

### Clean build artifacts

```bash
make -f makefile clean
```

### Suggested compiler flags for local hardening

You can extend `CXXFLAGS` in `makefile` for stricter builds, for example:

```make
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -O2
```

## Troubleshooting

- **`make: command not found`**
  - Install GNU Make, or use your platform-specific equivalent.
- **`g++: command not found`**
  - Install GCC/G++ (or update `CXX` in `makefile` for your compiler).
- **Executable does not run on Windows**
  - Ensure your compiler toolchain produced a native Windows executable and run it from the same shell environment.

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make focused changes with clear commit messages
4. Open a pull request with:
   - What changed
   - Why it changed
   - How to test it

## License

No license file is currently present in this repository.

If you plan to distribute or accept external contributions, add a `LICENSE` file (for example, MIT, Apache-2.0, or GPL-3.0).
