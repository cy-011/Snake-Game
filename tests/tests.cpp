#include "snake_logic.h"

#include <cassert>
#include <iostream>

int main()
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

    assert(start.row == 5 && start.col == 10);

    // All four walls.
    assert(isWall(Position{0, 10}));
    assert(isWall(Position{BOARD_HEIGHT - 1, 10}));
    assert(isWall(Position{5, 0}));
    assert(isWall(Position{5, BOARD_WIDTH - 1}));

    // Playable cells immediately inside the walls.
    assert(!isWall(Position{1, 1}));
    assert(!isWall(Position{1, BOARD_WIDTH - 2}));
    assert(!isWall(Position{BOARD_HEIGHT - 2, 1}));
    assert(!isWall(Position{BOARD_HEIGHT - 2, BOARD_WIDTH - 2}));

    // Positions beyond the board.
    assert(isWall(Position{-1, 10}));
    assert(isWall(Position{BOARD_HEIGHT, 10}));
    assert(isWall(Position{5, -1}));
    assert(isWall(Position{5, BOARD_WIDTH}));

    std::vector<Position> snake{
        Position{5, 10},  // Head.
        Position{5, 9},   // Body.
        Position{5, 8}    // Tail.
    };

    assert(isSnakeBody(snake, 5, 9));
    assert(isSnakeBody(snake, 5, 8));

    // The head is deliberately excluded.
    assert(!isSnakeBody(snake, 5, 10));

    // Matching only a row or column is not enough.
    assert(!isSnakeBody(snake, 5, 7));
    assert(!isSnakeBody(snake, 4, 9));

    // A snake with only a head has no body.
    std::vector<Position> singleSegment{Position{5, 10}};
    assert(!isSnakeBody(singleSegment, 5, 10));

    std::cout << "Movement, wall, and body tests passed.\n";

    return 0;
}