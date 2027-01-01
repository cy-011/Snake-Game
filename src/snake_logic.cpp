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