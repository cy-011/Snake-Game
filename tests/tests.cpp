#include "snake_logic.h"

#include <cassert>
#include <iostream>

void testMovement()
{
    Position start{5, 10};

    Position up = nextPosition(start, 'w');
    assert(up.row == 4 && up.col == 10);

    Position left = nextPosition(start, 'a');
    assert(left.row == 5 && left.col == 9);

    Position down = nextPosition(start, 's');
    assert(down.row == 6 && down.col == 10);

    Position right = nextPosition(start, 'd');
    assert(right.row == 5 && right.col == 11);

    // The original position must remain unchanged.
    assert(start.row == 5 && start.col == 10);

    std::cout << "Movement tests passed.\n";
}

void testWalls()
{
    // All four walls.
    assert(isWall(Position{0, 10}));
    assert(isWall(Position{BOARD_HEIGHT - 1, 10}));
    assert(isWall(Position{5, 0}));
    assert(isWall(Position{5, BOARD_WIDTH - 1}));

    // Playable corners.
    assert(!isWall(Position{1, 1}));
    assert(!isWall(Position{1, BOARD_WIDTH - 2}));
    assert(!isWall(Position{BOARD_HEIGHT - 2, 1}));
    assert(!isWall(Position{BOARD_HEIGHT - 2, BOARD_WIDTH - 2}));

    // Positions beyond the board.
    assert(isWall(Position{-1, 10}));
    assert(isWall(Position{BOARD_HEIGHT, 10}));
    assert(isWall(Position{5, -1}));
    assert(isWall(Position{5, BOARD_WIDTH}));

    std::cout << "Wall tests passed.\n";
}

void testBodyDetection()
{
    std::vector<Position> snake{
        Position{5, 10},
        Position{5, 9},
        Position{5, 8}
    };

    assert(isSnakeBody(snake, 5, 9));
    assert(isSnakeBody(snake, 5, 8));

    // The head is excluded.
    assert(!isSnakeBody(snake, 5, 10));

    // Matching only one coordinate is insufficient.
    assert(!isSnakeBody(snake, 5, 7));
    assert(!isSnakeBody(snake, 4, 9));

    std::vector<Position> singleSegment{Position{5, 10}};
    assert(!isSnakeBody(singleSegment, 5, 10));

    std::cout << "Body detection tests passed.\n";
}

void testBodyMovement()
{
    std::vector<Position> snake{
        Position{5, 10},
        Position{5, 9},
        Position{5, 8}
    };

    advanceSnake(snake, Position{5, 11}, false);

    assert(snake.size() == 3);
    assert(snake[0].row == 5 && snake[0].col == 11);
    assert(snake[1].row == 5 && snake[1].col == 10);
    assert(snake[2].row == 5 && snake[2].col == 9);

    std::cout << "Body movement tests passed.\n";
}

void testGrowth()
{
    std::vector<Position> snake{
        Position{5, 11},
        Position{5, 10},
        Position{5, 9}
    };

    advanceSnake(snake, Position{4, 11}, true);

    assert(snake.size() == 4);
    assert(snake[0].row == 4 && snake[0].col == 11);
    assert(snake[1].row == 5 && snake[1].col == 11);
    assert(snake[2].row == 5 && snake[2].col == 10);
    assert(snake[3].row == 5 && snake[3].col == 9);

    std::cout << "Growth tests passed.\n";
}

void testFullBoard()
{
    std::vector<Position> snake;

    // Build a connected path through every playable cell.
    for (int row = 1; row < BOARD_HEIGHT - 1; ++row)
    {
        if (row % 2 == 1)
        {
            for (int col = 1; col < BOARD_WIDTH - 1; ++col)
            {
                snake.push_back(Position{row, col});
            }
        }
        else
        {
            for (int col = BOARD_WIDTH - 2; col >= 1; --col)
            {
                snake.push_back(Position{row, col});
            }
        }
    }

    assert(isBoardFull(snake));

    // Remove the head, leaving its cell available for food.
    Position lastFood = snake.front();
    snake.erase(snake.begin());

    assert(snake.size() ==
           static_cast<std::size_t>(PLAYABLE_CELLS - 1));
    assert(!isBoardFull(snake));

    // Move into that cell and grow.
    advanceSnake(snake, lastFood, true);

    assert(isBoardFull(snake));
    assert(snake[0].row == lastFood.row);
    assert(snake[0].col == lastFood.col);
    assert(!isSnakeBody(snake, lastFood.row, lastFood.col));

    std::cout << "Full-board tests passed.\n";
}

int main()
{
    testMovement();
    testWalls();
    testBodyDetection();
    testBodyMovement();
    testGrowth();
    testFullBoard();

    std::cout << "All tests passed.\n";

    return 0;
}