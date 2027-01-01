#include <iostream>
#include <random>
#include <vector>
#include <string>
#include <termios.h>
#include <unistd.h>
#include <poll.h>
#include <chrono>
#include <thread>
#include <csignal>

constexpr int BOARD_WIDTH = 20;
constexpr int BOARD_HEIGHT = 10;

constexpr int PLAYABLE_CELLS =
    (BOARD_WIDTH - 2) * (BOARD_HEIGHT - 2);

volatile std::sig_atomic_t stopRequested = 0;

void handleInterrupt(int)
{
    stopRequested = 1;
}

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

int readMove(char &move, int timeoutMs)
{
    pollfd input{};
    input.fd = STDIN_FILENO;
    input.events = POLLIN;

    int result = poll(&input, 1, timeoutMs);

    if (result == -1)
    {
        return -1;
    }

    if (result == 0)
    {
        return 0;
    }

    if (input.revents & POLLIN)
    {
        return read(STDIN_FILENO, &move, 1) == 1 ? 1 : -1;
    }

    return -1;
}

void playRound()
{
    termios originalSettings{};
    
    if (tcgetattr(STDIN_FILENO, &originalSettings) == -1)
    {
        std::cerr << "Could not read terminal settings.\n"; // Print error message
        return;
    }

    termios gameSettings = originalSettings;

    gameSettings.c_lflag &= ~(ICANON | ECHO);
    gameSettings.c_cc[VMIN] = 1;
    gameSettings.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &gameSettings) == -1)
    {
        std::cerr << "Could not change terminal settings.\n";
        return;
    }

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

    std::string roundResult = "Input ended.";

    while (!stopRequested)
    {
        drawBoard(snake, food);
        std::cout << "Score: " << score << '\n';

        if (!message.empty())
        {
            std::cout << message << '\n';
            message.clear();
        }

        std::cout << "Move: w/a/s/d | Quit: q\n";
        std::cout.flush();

        auto nextMoveTime =
            std::chrono::steady_clock::now() + std::chrono::milliseconds(500);

        char move = direction;
        int inputResult = readMove(move, 500);

        if (inputResult == -1)
        {
            break;
        }

        if (move == 'q')
        {
            roundResult = "Thanks for playing!";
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
            move = direction;
        }

        if (move != 'w' && move != 'a' &&
            move != 's' && move != 'd')
        {
            message = "Invalid move.\n";
            move = direction;
        }

        direction = move;
        std::this_thread::sleep_until(nextMoveTime);

        if (stopRequested)
        {
            break;
        }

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
            roundResult = "Game over! You hit a wall.";
            break;
        }

        if (isSnakeBody(snake, head.row, head.col))
        {
            roundResult = "Game over! You hit yourself.";
            break;
        }

        if (head.row == food.row && head.col == food.col)
        {
            snake.push_back(previousTail);

            ++score;
            
            if (snake.size() == static_cast<std::size_t>(PLAYABLE_CELLS))
            {
                roundResult = "You win! You filled the board.";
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

    if (tcsetattr(STDIN_FILENO, TCSANOW, &originalSettings) == -1)
    {
        std::cerr << "Could not restore terminal settings.\n";
    }

    if (!stopRequested)
    {
        drawBoard(snake, food);
        std::cout << "Final score: " << score << '\n';
        std::cout << roundResult << '\n';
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
    struct sigaction action{};
    action.sa_handler = handleInterrupt;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;

    if (sigaction(SIGINT, &action, nullptr) == -1)
    {
        std::cerr << "Could not configure interrupt handling.\n";
        return 1;
    }

    do
    {
        playRound();
    }
    while (!stopRequested && askToPlayAgain());
    
    return 0;
}