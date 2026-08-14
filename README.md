# Connect Four AI

A command-line C++ strategy game with a computer opponent that searches future game states to choose its moves.

Originally developed as a university C++ course project. The project used a provided public interface/scaffolding; the board behavior, game logic, win detection, and player strategies were implemented as part of the assignment.

## Highlights

- Recursive minimax-style search for the `SmartPlayer`
- Human, basic computer, and smart computer player strategies
- Vertical, horizontal, and diagonal win detection
- Reversible moves for exploring future game states
- Object-oriented design with separate board, game, and player components
- Dynamic memory, STL containers, recursion, and copy semantics

## How it works

Players drop pieces into columns on a gravity-based board. The first player to connect the required number of pieces vertically, horizontally, or diagonally wins.

The smart player evaluates legal moves by recursively playing out future states. It favors outcomes that lead to a RED win and avoids outcomes that allow BLACK to win.

The included demo uses a 4-column by 4-level board where three connected pieces win. The computer plays RED and moves first.

## Build and run

Requires a C++ compiler such as `clang++` or `g++`.

```bash
clang++ -std=c++17 main.cpp Scaffold.cpp Game.cpp Player.cpp support.cpp -o connect-four
./connect-four
```

You can also use `g++` with the same arguments.

## Project structure

- `Scaffold.cpp` — board representation, move placement, undo, and display
- `Game.cpp` — turn management and game flow
- `Player.cpp` — human, basic, and smart player strategies
- `support.cpp` / `support.h` — win detection
- `provided.h` — public class interface supplied for the course project
- `main.cpp` — small playable demo
