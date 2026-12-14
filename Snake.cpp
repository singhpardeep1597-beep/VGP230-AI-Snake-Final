#include "Snake.h"
#include "Pathfinding.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>

bool operator==(Cell a, Cell b)
{
    return a.x == b.x && a.y == b.y;
}

bool operator!=(Cell a, Cell b)
{
    return !(a == b);
}

int Snake::Index(Cell cell) const
{
    return cell.y * columns + cell.x;
}

Cell Snake::Next(Cell cell, Cell direction) const
{
    return {(cell.x + direction.x + columns) % columns,
            (cell.y + direction.y + rows) % rows};
}

bool Snake::Occupied(Cell cell, bool includeTail) const
{
    int end = (int)player.size();
    if (!includeTail && end > 0)
        end--;
    for (int i = 0; i < end; i++)
    {
        if (cell == player[i])
            return true;
    }
    return false;
}

bool Snake::CanTurn(Cell direction) const
{
    return !(direction.x == -speed.x && direction.y == -speed.y);
}

bool Snake::IsAI() const
{
    return aiTime > 0.0;
}

void Snake::QueueTurn(Cell direction)
{
    if (!IsAI() && CanTurn(direction))
        nextSpeed = direction;
}

void Snake::Start(int width, int height)
{
    columns = width;
    rows = height;
    player.clear();
    player.push_back({GetRandomValue(0, columns - 1), GetRandomValue(0, rows - 1)});
    costs.resize(columns * rows);

    Cell center = {columns / 2, rows / 2};
    for (int y = 0; y < rows; y++)
    {
        for (int x = 0; x < columns; x++)
            costs[Index({x, y})] = std::max(1, 5 - std::abs(x - center.x) - std::abs(y - center.y));
    }

    score = 0;
    fruitEaten = 0;
    aiTime = 0.0;
    moveTime = 0.0;
    speed = {0, 0};
    nextSpeed = speed;
    target = missing;
    route = Route{};
    paused = false;
    gameOver = false;
    won = false;
    fruit = missing;
    power = missing;
    SpawnFruit(false);
    SpawnFruit(true);
}

void Snake::SetupDemo()
{
    Start(11, 8);
    SetRandomSeed(230);
    player = {{2, 4}, {1, 4}, {0, 4}};
    power = {3, 4};
    fruit = {7, 4};
    moveTime = -0.85;
}

void Snake::SetupBlockedDemo()
{
    Start(11, 8);
    player = {{0, 4}, {0, 3}, {1, 3}, {2, 3}, {3, 3},
              {3, 4}, {3, 5}, {2, 5}, {1, 5}, {1, 4}};
    speed = {0, 1};
    nextSpeed = speed;
    fruit = {2, 4};
    power = missing;
    aiTime = 10.0;
    moveTime = -0.45;
}

void Snake::SpawnFruit(bool special)
{
    Cell other = special ? fruit : power;
    std::vector<Cell> open;
    for (int y = 0; y < rows; y++)
    {
        for (int x = 0; x < columns; x++)
        {
            Cell cell = {x, y};
            if (cell != other && !Occupied(cell, true))
                open.push_back(cell);
        }
    }

    Cell& item = special ? power : fruit;
    item = missing;
    if (!open.empty())
        item = open[GetRandomValue(0, (int)open.size() - 1)];
}

void Snake::Step()
{
    Cell direction = nextSpeed;
    if (IsAI())
    {
        target = fruit != missing ? fruit : power;
        route = FindRoute(*this, target);
        direction = {0, 0};

        for (Cell option : directions)
        {
            Cell next = Next(player.front(), option);
            if (!CanTurn(option))
                continue;

            if (!route.steps.empty() && next == route.steps.front())
            {
                direction = option;
                break;
            }

            if (route.steps.empty() && !Occupied(next, next == fruit || next == power))
            {
                direction = option;
                break;
            }
        }

        if (direction == Cell{0, 0})
        {
            gameOver = true;
            return;
        }
    }
    if (direction == Cell{0, 0})
        return;

    Cell next = Next(player.front(), direction);
    bool ateFruit = next == fruit;
    bool atePower = next == power;
    if (Occupied(next, ateFruit || atePower))
    {
        gameOver = true;
        return;
    }

    player.insert(player.begin(), next);
    speed = direction;
    nextSpeed = direction;
    if (!ateFruit && !atePower)
    {
        player.pop_back();
        return;
    }

    score++;
    if (ateFruit)
    {
        fruitEaten++;
        fruit = missing;
    }
    if (atePower)
    {
        power = missing;
        aiTime = 10.0;
        target = missing;
        route = Route{};
    }

    if ((int)player.size() == columns * rows)
    {
        won = true;
        gameOver = true;
        return;
    }

    if (fruit == missing)
        SpawnFruit(false);
    if (power == missing && ((atePower && fruitEaten % 3 == 2) || (ateFruit && fruitEaten % 3 == 0)))
        SpawnFruit(true);
}

void Snake::Advance(double elapsed)
{
    if (paused || gameOver)
        return;

    const double moveInterval = 1.0 / 3.0;
    while (elapsed > 0.0 && !gameOver)
    {
        double chunk = std::min(elapsed, moveInterval - moveTime);
        if (IsAI())
            aiTime = std::max(0.0, aiTime - chunk);
        if (!IsAI())
        {
            route = Route{};
            target = missing;
        }

        moveTime += chunk;
        elapsed -= chunk;
        if (moveTime >= moveInterval)
        {
            moveTime = 0.0;
            Step();
        }
    }
}
