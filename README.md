# Snake Game

A terminal-based Snake game built while learning C++. Built and tested on macOS.

Control the snake, collect food to grow, and avoid walls and your own body.

## Features

- Automatic movement with WASD controls.
- Food collection, growth, and scoring.
- Random food placement that avoids the snake.
- Wall and self-collision detection.
- Prevention of direct reversal.
- Full-board win detection.
- Replay with a fresh snake and score.
- Terminal settings restored after a round, Ctrl+C, or a handled standard exception.

## Screenshot

![Snake_gameplay_in_the_terminal](docs/gameplay.png)

## Requirements

- macOS.
- A C++17 compiler, such as Apple Clang.
- Make.
- A terminal supporting ANSI escape sequences.

The game uses POSIX terminal APIs and does not currently support Windows directly. No third-party libraries are required.

## Build and Run

From the project root:

```bash
make
./snake
```

Run in macOS Terminal or VS Code’s integrated terminal.

## Controls

| Key | Action |
|---|---|
| W | Move up |
| A | Move left |
| S | Move down |
| D | Move right |
| Q | End the round |
| Ctrl+C | Exit the program |

Use lowercase movement keys. During a round, keys work without pressing Enter.

At the replay prompt, enter `y` or `n` and press Enter. Uppercase `Y` and `N` are also accepted.

## Rules

- The snake starts with three segments and moves every 500 milliseconds.
- Each piece of food adds one segment and one point.
- Hitting a wall or the snake’s body ends the round.
- Direct reversal is rejected; the snake continues in its current direction.
- Filling all 144 playable cells wins the round.

The board is 20 columns by 10 rows, including its walls.

## Tests

Build and run the automated logic tests:

```bash
make test
```

The tests cover:

- Movement in all four directions.
- Wall detection and playable boundaries.
- Body detection.
- Body movement without growth.
- Growth and preservation of the previous tail.
- Growth into the final free cell and full-board detection.

Terminal input, replay, display, and cleanup were checked manually.

## Project Structure

- `src/main.cpp` — terminal display, input, timing, and round management.
- `src/snake_logic.cpp` — movement, body updates, and board checks.
- `include/snake_logic.h` — shared types, constants, and function declarations.
- `tests/tests.cpp` — automated logic tests.
- `Makefile` — build, test, and clean commands.

## Clean

Remove the compiled game and test executables:

```bash
make clean
```

## Learning Focus

This project practises structs, vectors, functions, references, const correctness, header and source files, assertions, and automatic resource cleanup with a destructor.