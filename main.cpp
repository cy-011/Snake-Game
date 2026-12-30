#include <iostream>

constexpr int BOARD_WIDTH = 20;
constexpr int BOARD_HEIGHT = 10;

void drawBoard(int snakeRow, int snakeCol)
{
    for (int row = 0; row < BOARD_HEIGHT; ++row)
    {
        for (int col = 0; col < BOARD_WIDTH; ++col)
        {
            if (row == 0 || row == BOARD_HEIGHT - 1 ||
                col == 0 || col == BOARD_WIDTH - 1)
            {
                std::cout << '#';
            }
            else if (row == snakeRow && col == snakeCol)
            {
                std::cout << '0';
            }
            else
            {
                std::cout << ' ';
            }
        }

        std::cout << '\n';
    }
}

int main()
{
    int snakeRow = BOARD_HEIGHT / 2;
    int snakeCol = BOARD_WIDTH / 2;

    std::cout << "Snake Game\n";
    drawBoard(snakeRow, snakeCol);

    char move;

    std::cout << "Enter a move (w/a/s/d): ";

    if (!(std::cin >> move))
    {
        return 0;
    }

    while (true)
    {
        drawBoard(snakeRow, snakeCol);

        char move;
        std::cout << "Enter a move (w/a/s/d): ";

        if (!(std::cin >> move))
        {
            break;
        }

        if (move == 'q')
        {
            std::cout << "Thanks for playing!\n";
            break;
        }

        switch (move)
        {
            case 'w':
                --snakeRow;
                break;

            case 'a':
                ++snakeRow;
                break;

            case 's':
                --snakeCol;
                break;

            case 'd':
                ++snakeCol;
                break;

            default:
                std::cout << "Invalid move.\n";
                break;
        }

        if (snakeRow <= 0 || snakeRow >= BOARD_HEIGHT - 1 ||
            snakeCol <= 0 || snakeCol >= BOARD_WIDTH - 1)
        {
            std::cout << "Game over! You hit a wall.\n";
            break;
        }
    }

    return 0;
}