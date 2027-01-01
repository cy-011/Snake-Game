#include "snake_logic.h"

Position nextPosition(Position position, char direction)
{
    switch (direction)
    {
        case 'w':
            --position.row;
            break;
        
        case 'a':
            --position.col;
            break;
        
        case 's':
            ++position.row;
            break;
        
        case 'd':
            ++position.col;
            break;
    }

    return position;
}

bool isWall(const Position &position)
{
    return position.row <= 0 ||
           position.row >= BOARD_HEIGHT - 1 ||
           position.col <= 0 ||
           position.col >= BOARD_WIDTH - 1;
}

bool isSnakeBody(const std::vector<Position> &snake, int row, int col)
{
    for (std::size_t i = 1; i < snake.size(); i++)
    {
        if (snake[i].row == row && snake[i].col == col)
        {
            return true;
        }
    }

    return false;
}

void advanceSnake(std::vector<Position> &snake,
                  const Position &newHead, bool grow)
{
    Position previousTail = snake.back();

    for (std::size_t i = snake.size() - 1; i > 0; --i)
    {
        snake[i] = snake[i - 1];
    }

    snake[0] = newHead;

    if (grow)
    {
        snake.push_back(previousTail);
    }
}

bool isBoardFull(const std::vector<Position> &snake)
{
    return snake.size() == static_cast<std::size_t>(PLAYABLE_CELLS);
}