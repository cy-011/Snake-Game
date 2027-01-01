#ifndef SNAKE_LOGIC_H
#define SNAKE_LOGIC_H

#include <vector>

inline constexpr int BOARD_WIDTH = 20;
inline constexpr int BOARD_HEIGHT = 10;

inline constexpr int PLAYABLE_CELLS =
    (BOARD_WIDTH - 2) * (BOARD_HEIGHT - 2);

struct Position
{
    int row;
    int col;
};

Position nextPosition(Position position, char direction);

bool isWall(const Position &position);

bool isSnakeBody(const std::vector<Position> &snake, int row, int col);

void advanceSnake(std::vector<Position> &snake,
                  const Position &newHead, bool grow);

bool isBoardFull(const std::vector<Position> &snake);

#endif