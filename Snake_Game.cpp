#include <iostream>
#include <vector>
#include <conio.h>
#include <cctype>
#include <cstdlib>
#include <cstdlib>
#include <windows.h>

int gameDimH;   // Global gameDim because I want to use it everywhere \/-_-\/
int gameDimW;   // H - height; W - width

void SetCursorPosition(int x, int y)                                // -------------------- //
{                                                                   //                      //
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);                  //  Makes the printing  //
    COORD pos = { static_cast<SHORT>(x), static_cast<SHORT>(y) };   //  smoother            //
    SetConsoleCursorPosition(hOut, pos);                            // (Idk how this works) //
}                                                                   // -------------------- //

// --------------------------- CLASS 1: POSTION ----------------------------- //

class Position      // Class for getting x and y coordinates    //
{                   // of the snake's body parts, food etc.     //
    private:
        int x;
        int y;
    public:
        // Constructor with starting position as default
        Position(int x = 16, int y = 16);

        // Getters
        int getX();
        int getY();

        // Setters
        void setX(int newX);
        void setY(int newY);
};

Position::Position(int x, int y)
{
    this->x = x;
    this->y = y;
}
int Position::getX()
{
    return x;
}
int Position::getY()
{
    return y;
}
void Position::setX(int newX)
{
    x = newX;
}
void Position::setY(int newY)
{
    y = newY;
}

// --------------------------- CLASS 2: SNAKE ------------------------------- //

class Snake
{
    private:
        // Every body part will have x and y from Position
        std::vector <Position> body;
        char direction;
        bool Started = false;   // Check if you need to wait for the first input    //
                                // (I want to freeze the game until Started = true) //
    public:
        // Constructor for snake
        void Initialize(int dimensionH, int dimensionW);

        // Update input if necessary
        void Input();

        // Move snake in direction WASD
        void Move();

        // Getters
        void GetHead(int &x, int &y);
        int GetSize();

        // Check collisions with self / border
        bool IsOnBody(int n, int x, int y);
        void CheckCollision(bool &gameOver);

        // Grow if food is eaten
        void Grow();
};

void Snake::Initialize(int dimensionH, int dimensionW)
{
    body.emplace_back(dimensionW/2, dimensionH/2);      // first 3 body parts + default direction
    body.emplace_back(dimensionW/2, dimensionH/2 + 1);
    body.emplace_back(dimensionW/2, dimensionH/2 + 2);
    direction = 'w';
}
void Snake::Input()
{
    // Only WASD and direction stays same if nothing is pressed
    // Also you can't go against the snake's current direction
    if (!Started)
    {
        while (true)
        {
            char input = getch();
            input = std::tolower(static_cast<unsigned char>(input));
            if ((input == 'w' || input == 'a' || input == 's' || input == 'd')
                && !(   (input == 'w' && direction == 's') ||
                        (input == 'a' && direction == 'd') ||
                        (input == 's' && direction == 'w') ||
                        (input == 'd' && direction == 'a')  ))
            {
                direction = input;
                Started = true;
                break;
            }
        }
    }else if (kbhit())
    {
        char input = getch();
        input = std::tolower(static_cast<unsigned char>(input));
        if (input == 'w' || input == 'a' || input == 's' || input == 'd')
        {
            if (!(  (input == 'w' && direction == 's') ||
                    (input == 'a' && direction == 'd') ||
                    (input == 's' && direction == 'w') ||
                    (input == 'd' && direction == 'a')  ))
                {
                    direction = input;
                }
        }
    }
}
void Snake::Move()
{
    int newX = body[0].getX();
    int newY = body[0].getY();
    switch (direction)
    {
        case 'w':
            newY--;
            break;
        case 'a':
            newX--;
            break;
        case 's':
            newY++;
            break;
        case 'd':
            newX++;
            break;
        default:
            break;
    }
    body.emplace(body.begin(), newX, newY);
    body.pop_back();
}
void Snake::Grow()
{
    int newX = body.back().getX();
    int newY = body.back().getY();
    body.emplace_back(newX, newY); // Add an element on the back
}
bool Snake::IsOnBody(int n, int x, int y)
{
    // Helper for Collisions, Food Respawn and Draw
    while (static_cast<size_t>(n) < body.size())
    {
        if (x == body[n].getX() && y == body[n].getY())
        {
            return true;
        }
        n++;
    }
    return false;
}
void Snake::GetHead(int &x, int &y)
{
    x = body.front().getX();
    y = body.front().getY();
}
void Snake::CheckCollision(bool &gameOver)
{
    int x, y;
    GetHead(x, y);
    if (IsOnBody(1, x, y) || x <= 0 || x >= gameDimW - 1|| y <= 0 || y >= gameDimH - 1)
    {
        gameOver = true;
    }
}
int Snake::GetSize()
{
    return body.size();
}

// --------------------------- CLASS 3: FOOD -------------------------------- //

class Food
{
    private:
        Position f_place;
        int result = 0;
    public:
        void Respawn(int dimensionH, int dimensionW, Snake &snake);  // Respawn food on random place
        bool FoodTouched(Snake &snake);             // Check if food is eaten by snake

        void GetXY(int &x, int &y);
        int GetResult();
};

void Food::Respawn(int dimensionH, int dimensionW, Snake &snake)
{
    int randX;
    int randY;

    do
    {
        randX = rand() % (dimensionW - 2) + 1;
        randY = rand() % (dimensionH - 2) + 1;

    }while (snake.IsOnBody(0, randX, randY));

    f_place.setX(randX);
    f_place.setY(randY);
    result++;
}
bool Food::FoodTouched(Snake &snake)
{
    int fx = f_place.getX();
    int fy = f_place.getY();
    int x, y;
    snake.GetHead(x, y);
    if (fx == x && fy == y)
    {
        return true;
    }else
    {
        return false;
    }
}
void Food::GetXY(int &x, int &y)
{
    x = f_place.getX();
    y = f_place.getY();
}
int Food::GetResult()
{
    return result - 1;
}

// --------------------------- CLASS 4: BOARD ------------------------------- //

class Board
{
    private:
        int width;
        int height;
    public:
        void SetSize(int x, int y);             // Set board dimensions (x and 2x)
        void WaitStartScreen();                 // Press a key to play...
        void Draw(Snake &snake, Food &food);    // Draw Board with snake, food, borders
        void GameOverScreen();                  // Game Over!
};

void Board::SetSize(int x, int y)
{
    this->width = x;
    this->height = y;
}
void Board::WaitStartScreen()
{
    while (true)
    {
        std::cout << "Play Snake Game?\nPress any key to start... ";
        while(!kbhit()) {}
        getch();
        break;
    }
}
void Board::Draw(Snake &snake, Food &food)
{
    SetCursorPosition(0, 0);

    int headX, headY;
    snake.GetHead(headX, headY);

    int foodX, foodY;
    food.GetXY(foodX, foodY);

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Draw borders
            if (i == 0 || i == height - 1 || j == 0 || j == width - 1)
            {
                std::cout << "#";
            }
            // Snake head
            else if (i == headY && j == headX)
            {
                std::cout << "O";
            }
            // Snake body
            else if (snake.IsOnBody(1, j, i))  // skip index 0 (the head)
            {
                std::cout << "o";
            }
            // Food
            else if (i == foodY && j == foodX)
            {
                std::cout << "*";
            }
            // Empty space
            else
            {
                std::cout << " ";
            }
        }
        std::cout << "\n";
    }
    std::cout << "\nFruits eaten: " << food.GetResult() << "\n";
}
void Board::GameOverScreen()
{
    std::cout << "\nGame Over!\n";
}

// --------------------------- CLASS 5: GAME -------------------------------- //

class Game
{
    private:
        bool gameOver = false;
        Snake snake;
        Food food;
        Board board;
    public:
        Game(int dimensionH, int dimensionW);    // Initialize objects
        void Run();             // Game loop
};

Game::Game (int dimensionH, int dimensionW)
{
    gameDimH = dimensionH;
    gameDimW = dimensionW;
    board.SetSize(gameDimW, gameDimH);
    snake.Initialize(gameDimH, gameDimW);
    food.Respawn(gameDimH, gameDimW, snake);
}
void Game::Run ()
{
    board.WaitStartScreen();
    while (!gameOver)
    {
        board.Draw(snake, food);
        snake.Input();
        snake.Move();
        if (food.FoodTouched(snake))
        {
            snake.Grow();
            food.Respawn(gameDimH, gameDimW, snake);
        }
        snake.CheckCollision(gameOver);

        Sleep(30);  // Set game speed in ms
    }
    board.GameOverScreen();
}

// --------------------------- MAIN FUNCTION -------------------------------- //

int main ()
{
    srand(time(0)); // Makes rand() give different vallues every time
    Game game(20, 40);  // Sets the board: 20x40
    game.Run();
        
    return 0;
}