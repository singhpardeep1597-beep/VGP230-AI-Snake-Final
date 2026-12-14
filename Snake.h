#pragma once
#include <vector>

struct Cell
{
    int x;
    int y;
};

bool operator==(Cell a, Cell b);
bool operator!=(Cell a, Cell b);

const Cell directions[4] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
const Cell missing = {-1, -1};

struct Route
{
    std::vector<Cell> steps;
    int cost = 0;
};

class Snake
{
public:
    int columns = 11;
    int rows = 8;
    std::vector<Cell> player;
    std::vector<int> costs;
    Cell fruit = missing;
    Cell power = missing;
    Cell speed = {0, 0};
    Cell nextSpeed = {0, 0};
    Cell target = missing;
    Route route;
    int score = 0;
    int fruitEaten = 0;
    double aiTime = 0;
    double moveTime = 0;
    bool paused = false;
    bool gameOver = false;
    bool won = false;

    void Main(bool record);
    void Start(int width, int height);
    void SetupDemo();
    void SetupBlockedDemo();
    int Index(Cell cell) const;
    Cell Next(Cell cell, Cell direction) const;
    bool Occupied(Cell cell, bool includeTail) const;
    bool CanTurn(Cell direction) const;
    bool IsAI() const;
    void QueueTurn(Cell direction);
    void SpawnFruit(bool special);
    void Step();
    void Advance(double elapsed);
    void Input();
    void Draw() const;
};
