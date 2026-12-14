# Board Games Framework (C++)

A console-based collection of board games built on a reusable, template-based C++ framework. Each game extends the shared base classes, so adding a new game only requires defining its board rules and, optionally, an AI player.

Every game can be played by any mix of three player types: **Human**, **Random**, and **Minimax AI**.

## Games

| Game | Board | Description |
| --- | --- | --- |
| **XO (Tic-Tac-Toe)** | 3x3 | Classic game for two players. |
| **SUS** | 3x3 | Score points by completing the sequence S-U-S. |
| **Number15** | 3x3 | Place numbers 1-9 so that a line adds up to 15. |
| **Four-in-a-Row** | 6x7 | Connect four marks in a line. |

## Rules

### XO (Tic-Tac-Toe)
- Player X and Player O take turns placing their mark on the 3x3 grid.
- The first player to get three marks in a row (horizontal, vertical, or diagonal) wins.
- If the grid fills with no winner, the game is a draw.

### SUS
- The first player chooses `S` or `U`; the second player gets the other letter. Each player only places their own letter.
- Players take turns placing their letter in any empty square.
- Whenever a move completes S-U-S in a straight line (row, column, or diagonal), the player who made it scores a point. One move can score more than once.
- The game ends when the grid is full. The player with the higher score wins; equal scores are a draw.

### Number15
- One player places odd numbers (1, 3, 5, 7, 9) and the other places even numbers (2, 4, 6, 8).
- Each number from 1 to 9 can be used only once, in any empty square.
- The player who completes a row, column, or diagonal whose three numbers add up to 15 wins.
- If all nine squares are filled with no such line, the game is a draw.

### Four-in-a-Row
- The board is a 6-row by 7-column grid.
- Players take turns placing a mark (`X` goes first) in the lowest available square of a column.
- The first player to get four marks in a row (horizontal, vertical, or diagonal) wins.
- If the grid fills with no winner, the game is a draw.

## Player Types

| Type | Behavior |
| --- | --- |
| Human | Enters moves from the console. |
| Random | Picks a random valid move. |
| AI | Minimax-based player. In Four-in-a-Row it uses alpha-beta pruning with a depth limit of 5 and a heuristic board evaluation. |

## Framework

`BoardGame_Framework.h` defines generic classes in the `bgf` namespace:

- `Board<T>`: grid storage and the interface every game implements (`update_board`, `undo_move`, `is_win`, `is_draw`, `get_valid_moves`, `clone`)
- `Move<T>`: a move with its position and symbol
- `Player<T>` and `RandomPlayer<T>`: player base class and a random player
- `UI<T>` and `ConsoleUI<T>`: input and display layer
- `GameEngine<T>`: runs the game loop for any board, players, and UI

Each game provides its own `Board` (for example `FourInARowBoard`), `MinimaxPlayer`, and `ConsoleUI`, all derived from these base classes.

## Project Structure

```
.
├── BoardGame_Framework.h        # Shared template-based framework
├── main.cpp                     # Entry point and game menu
├── XO_Game/                     # XO (Tic-Tac-Toe)
├── SUS_Game/                    # SUS
├── Numerical_Game/              # Number15
└── FourInARow/                  # Four-in-a-Row
```

## Build and Run

Requires a C++17 compiler (for example `g++`).

```bash
g++ -std=c++17 -I. main.cpp XO_Game/*.cpp SUS_Game/*.cpp Numerical_Game/*.cpp FourInARow/*.cpp -o game
./game        # on Windows: game.exe
```

Choose a game from the menu, then set up each player's name and type.

## Author

Abdulrhman El-Behiry: [GitHub](https://github.com/abdulrhman-elbehiry) | [LinkedIn](https://www.linkedin.com/in/abdelrhman-elbehiry)
