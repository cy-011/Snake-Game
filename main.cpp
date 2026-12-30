#include <iostream>
#include <random>

constexpr int BOARD_WIDTH = 20;
constexpr int BOARD_HEIGHT = 10;

void drawBoard(int snakeRow, int snakeCol, int foodRow, int foodCol)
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
            else if (row == foodRow && col == foodCol)
            {
                std::cout << '*';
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

    int foodRow = 2;
    int foodCol = 5;

    std::cout << "Snake Game\n";
    drawBoard(snakeRow, snakeCol, foodRow, foodCol);

    char move;

    std::cout << "Enter a move (w/a/s/d), or q to quit: ";

    if (!(std::cin >> move))
    {
        return 0;
    }

    int score = 0;

    std::random_device seed;
    std::mt19937 generator(seed());

    std::uniform_int_distribution<int> randomRow(1, BOARD_HEIGHT - 2);
    std::uniform_int_distribution<int> randomCol(1, BOARD_WIDTH - 2);

    while (true)
    {
        drawBoard(snakeRow, snakeCol, foodRow, foodCol);

        char move;
        std::cout << "Enter a move (w/a/s/d), or q to quit: ";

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
                --snakeCol;
                break;

            case 's':
                ++snakeRow;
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

        if (snakeRow == foodRow && snakeCol == foodCol)
        {
            ++score;
            std::cout << "You ate the food! Score: " << score << '\n';
            
            do
            {
                foodRow = randomRow(generator);
                foodCol = randomCol(generator);
            }
            while (foodRow == snakeRow && foodCol == snakeCol);
        }
    }

    return 0;
}