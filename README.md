# Board Games Framework (C++) 

A console-based collection of board games built on a reusable, template-based C++ framework. Each game extends the shared base classes, so adding a new game only requires defining its board rules and player logic.

## Games

| Game | Description |
| --- | --- |
| **Four-in-a-Row** | 6x7 grid. Players take turns placing a mark in the lowest free square of a column. The first to connect four marks horizontally, vertically, or diagonally wins. Includes a computer-controlled opponent (AI). |
| **XO (Tic-Tac-Toe)** | Classic 3x3 game for two players. |
| **SUS** | 3x3 grid. Players place `S` or `U` in empty squares and score a point each time they complete the sequence S-U-S in a line. The highest score when the grid is full wins. |
| **Numerical Game** | [One-line description of the rules] |

## Framework

`BoardGame_Framework.h` defines generic classes in the `bgf` namespace:

- `Board<T>`: grid storage, move validation, win and draw checks (overridden by each game)
- `Move<T>`: a move with its position and symbol
- `Player<T>`: a player and its symbol

Each game (for example `FourInARowBoard`) inherits from `Board<T>` and implements `update_board`, `undo_move`, `is_win`, and `is_draw`.

## Project Structure

```
.
├── BoardGame_Framework.h   # Shared template-based framework
├── main.cpp                # Entry point
├── XO_Game/                # XO (Tic-Tac-Toe)
├── SUS_Game/               # SUS game
├── Numerical_Game/         # Numerical game
└── ...                     # Four-in-a-Row files
```

## Build and Run

Requires a C++17 compiler (for example `g++`).

```bash
g++ -std=c++17 main.cpp XO_Game/*.cpp SUS_Game/*.cpp Numerical_Game/*.cpp -o game
./game        # on Windows: game.exe
```

Add the Four-in-a-Row source files to the command if they live in their own folder.

## Four-in-a-Row Rules

- The board is a 6-row by 7-column grid.
- The first player places an `X` in the lowest available square of any column.
- Players alternate, always playing in the lowest available square of a column.
- The first player to get four marks in a row (horizontal, vertical, or diagonal) wins.
- If the grid fills with no winner, the game is a draw.

## SUS Rules

- The board is a 3x3 grid, empty at the start.
- Players take turns placing an `S` or a `U` in any empty square.
- Whenever a move completes the sequence S-U-S in a straight line (horizontal, vertical, or diagonal), the player who made it scores a point. One move can score more than once.
- The game ends when the grid is full. The player with the higher score wins; equal scores are a draw.

## Author

Abdulrhman El-Behiry: [GitHub](https://github.com/abdulrhman-elbehiry) | [LinkedIn](https://www.linkedin.com/in/abdelrhman-elbehiry)

Repository: https://github.com/abdulrhman-elbehiry/Games
