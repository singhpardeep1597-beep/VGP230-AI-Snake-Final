#include "Snake.h"
#include "Pathfinding.h"
#include "raylib.h"
#include <cmath>
#include <cstdlib>
#include <iostream>

void Check(bool ok, const char* name)
{
    if (!ok)
    {
        std::cerr << "FAIL: " << name << '\n';
        std::exit(1);
    }
    std::cout << "PASS: " << name << '\n';
}

int main()
{
    SetRandomSeed(230);
    Snake game;
    game.Start(9, 7);
    Check(!game.IsAI() && game.score == 0 && game.player.size() == 1, "Human start");
    Check(game.fruit != game.power && !game.Occupied(game.fruit, true) &&
          !game.Occupied(game.power, true), "Fruit spawns on free separate cells");

    for (int width : {9, 11, 17})
    {
        int height = width - 2;
        game.Start(width, height);
        Cell center{width / 2, height / 2};
        Check(game.costs.size() == (size_t)(width * height) &&
              game.costs[game.Index(center)] == 5 &&
              game.costs[game.Index({center.x - 3, center.y})] == 2 &&
              game.costs[game.Index({0, 0})] == 1, "Resized grid and 1-5 terrain");
        Check(game.Next({0, 0}, {-1, 0}) == Cell{width - 1, 0} &&
              game.Next({0, 0}, {0, -1}) == Cell{0, height - 1}, "Original edge wrap");
    }

    game.SetupDemo();
    game.QueueTurn({1, 0});
    game.Step();
    Check(game.IsAI() && game.aiTime == 10.0 && game.score == 1 &&
          game.player.size() == 4, "Power fruit grows the snake and starts ten seconds");
    Check(game.nextSpeed == Cell{1, 0}, "Movement direction preserved");
    game.QueueTurn({0, -1});
    Check(game.nextSpeed == Cell{1, 0}, "Manual input is ignored in AI mode");

    Route cheaper = FindRoute(game, game.fruit);
    Route shorter = FindRoute(game, game.fruit, false);
    std::cout << "Weighted demo: " << cheaper.steps.size() << " steps / cost " << cheaper.cost
              << "; fewest steps: " << shorter.steps.size() << " / cost " << shorter.cost << '\n';
    Check(!cheaper.steps.empty() && cheaper.cost < shorter.cost &&
          cheaper.steps.size() > shorter.steps.size(), "Longer route is cheaper than shortest route");
    for (Cell cell : cheaper.steps)
        if (game.Occupied(cell, true))
            Check(false, "Planner avoided body and tail");

    for (int i = 0; i < 13 && game.score < 2; i++)
        game.Step();
    Check(game.score >= 2 && game.fruit != missing && !game.gameOver, "AI collects and spawns the next fruit");
    Cell nextTarget = game.fruit;
    game.Step();
    Check(game.target == nextTarget, "AI replans to the new target on the next move");

    game.Start(11, 8);
    game.player = {{3, 3}, {2, 3}, {1, 3}};
    game.speed = {1, 0};
    game.nextSpeed = game.speed;
    game.fruit = missing;
    game.power = {4, 3};
    game.aiTime = 2.75;
    game.Step();
    Check(game.aiTime == 10.0 && game.score == 1, "Second power fruit refreshes the timer");

    game.moveTime = -20.0;
    game.paused = true;
    game.Advance(5.0);
    Check(game.aiTime == 10.0, "Pause does not consume active gameplay time");
    game.paused = false;
    game.Advance(9.99);
    Check(game.IsAI() && std::abs(game.aiTime - 0.01) < 0.0001, "AI remains active just before ten seconds");
    Cell head = game.player.front();
    int length = (int)game.player.size();
    game.Advance(0.02);
    Check(!game.IsAI() && game.player.front() == head && (int)game.player.size() == length &&
          game.score == 1, "Expiry returns control without resetting progress");
    game.QueueTurn({0, -1});
    Check(game.nextSpeed == Cell{0, -1}, "Manual input returns");
    game.QueueTurn({-1, 0});
    Check(game.nextSpeed == Cell{0, -1}, "Opposite turn is rejected");

    game.SetupBlockedDemo();
    Check(FindRoute(game, game.fruit).steps.empty(), "Enclosed fruit including tail has no route");
    head = game.player.front();
    game.Step();
    Check(!game.gameOver && game.player.front() != head && game.route.steps.empty(),
          "Unreachable fruit takes a safe fallback step");
    game.Step();
    Check(!game.route.steps.empty() && !game.gameOver, "AI replans after the tail frees a route");

    game.Start(11, 8);
    game.player = {{4, 4}, {3, 4}, {3, 3}, {4, 3}, {5, 3}, {5, 4}, {5, 5}, {4, 5}, {3, 5}};
    game.speed = {1, 0};
    game.nextSpeed = game.speed;
    game.aiTime = 10;
    game.fruit = {8, 5};
    game.power = missing;
    game.Step();
    Check(game.gameOver && !game.won, "No legal AI movement triggers normal game over");

    game.Start(11, 8);
    game.player = {{4, 4}, {4, 3}, {5, 3}, {5, 4}, {6, 4}};
    game.fruit = {0, 0};
    game.power = {0, 1};
    game.speed = {0, 1};
    game.QueueTurn({1, 0});
    game.Step();
    Check(game.gameOver, "Human self-collision");
    game.Start(11, 8);
    game.player = {{4, 4}};
    game.fruit = {0, 0};
    game.power = {0, 1};
    game.QueueTurn({1, 0});
    game.Step();
    Check(game.player.front() == Cell{5, 4} && game.score == 0 && !game.gameOver,
          "Human can cross the cost-five cell normally");
    return 0;
}
