#include <iostream>
#include <random>
#include <vector>
#include <string>

constexpr int BOARD_WIDTH = 20;
constexpr int BOARD_HEIGHT = 10;

constexpr int PLAYABLE_CELLS =
    (BOARD_WIDTH - 2) * (BOARD_HEIGHT - 2);

struct Position
{
    int row;
    int col;
};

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

void drawBoard(const std::vector<Position> &snake, const Position &food)
{
    std::cout << "\033[2J\033[H";

    for (int row = 0; row < BOARD_HEIGHT; ++row)
    {
        for (int col = 0; col < BOARD_WIDTH; ++col)
        {
            if (row == 0 || row == BOARD_HEIGHT - 1 ||
                col == 0 || col == BOARD_WIDTH - 1)
            {
                std::cout << '#';
            }
            else if (row == snake[0].row && col == snake[0].col)
            {
                std::cout << '0';
            }
            else if (isSnakeBody(snake, row, col))
            {
                std::cout << 'o';
            }
            else if (row == food.row && col == food.col)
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

void playRound()
{
    Position head{BOARD_HEIGHT / 2, BOARD_WIDTH / 2};

    std::vector<Position> snake{
        head,
        Position{head.row, head.col - 1},
        Position{head.row, head.col - 2}
    };

    Position food{2, 5};

    std::cout << "Snake Game\n";

    int score = 0;

    std::random_device seed;
    std::mt19937 generator(seed());

    std::uniform_int_distribution<int> randomRow(1, BOARD_HEIGHT - 2);
    std::uniform_int_distribution<int> randomCol(1, BOARD_WIDTH - 2);

    char direction = 'd';
    std::string message;

    while (true)
    {
        drawBoard(snake, food);
        std::cout << "Score: " << score << '\n';

        if (!message.empty())
        {
            std::cout << message << '\n';
            message.clear();
        }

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

        if ((move == 'w' && head.row - 1 == snake[1].row &&
                            head.col == snake[1].col) ||
            (move == 'a' && head.row == snake[1].row &&
                            head.col - 1 == snake[1].col) ||
            (move == 's' && head.row + 1 == snake[1].row &&
                            head.col == snake[1].col) ||
            (move == 'd' && head.row == snake[1].row &&
                            head.col + 1 == snake[1].col))
        {
            message = "You cannot reverse into your body.\n";
            continue;
        }

        if (move != 'w' && move != 'a' &&
            move != 's' && move != 'd')
        {
            message = "Invalid move.\n";
            continue;
        }

        direction = move;

        switch (direction)
        {
            case 'w':
                --head.row;
                break;

            case 'a':
                --head.col;
                break;

            case 's':
                ++head.row;
                break;

            case 'd':
                ++head.col;
                break;

            default:
                std::cout << "Invalid move.\n";
                break;
        }

        Position previousTail = snake.back();

        if (head.row != snake[0].row || head.col != snake[0].col)
        {
            for (std::size_t i = snake.size() - 1; i > 0; --i)
            {
                snake[i] = snake[i - 1];
            }

            snake[0] = head;
        }

        if (head.row <= 0 || head.row >= BOARD_HEIGHT - 1 ||
            head.col <= 0 || head.col >= BOARD_WIDTH - 1)
        {
            std::cout << "Game over! You hit a wall.\n";
            break;
        }

        if (isSnakeBody(snake, head.row, head.col))
        {
            std::cout << "Game over! You hit yourself.\n";
            break;
        }

        if (head.row == food.row && head.col == food.col)
        {
            snake.push_back(previousTail);

            ++score;
            
            if (snake.size() == static_cast<std::size_t>(PLAYABLE_CELLS))
            {
                std::cout << "You win! You filled the board.\n";
                break;
            }

            do
            {
                food.row = randomRow(generator);
                food.col = randomCol(generator);
            }
            while ((food.row == head.row && food.col == head.col) ||
                    isSnakeBody(snake, food.row, food.col));
        }
    }
}

bool askToPlayAgain()
{
    while (true)
    {
        char answer;
        std::cout << "Play again? (y/n): ";

        if (!(std::cin >> answer))
        {
            return false;
        }

        if (answer == 'y' || answer == 'Y')
        {
            return true;
        }

        if (answer == 'n' || answer == 'N')
        {
            return false;
        }

        std::cout << "Please enter y or n.\n";
    }
}

int main()
{
    do
    {
        playRound();
    }
    while (askToPlayAgain());
    
    return 0;
}