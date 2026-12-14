#include "Pathfinding.h"
#include <algorithm>
#include <climits>

Route FindRoute(const Snake& game, Cell goal, bool weighted)
{
    Route result;
    if (goal == missing || goal == game.player.front() || game.Occupied(goal, true))
        return result;

    int total = game.columns * game.rows;
    int start = game.Index(game.player.front());
    int end = game.Index(goal);
    std::vector<int> distance(total, INT_MAX);
    std::vector<int> previous(total, -1);
    std::vector<bool> visited(total, false);
    distance[start] = 0;

    for (int count = 0; count < total; count++)
    {
        int current = -1;
        for (int i = 0; i < total; i++)
        {
            if (!visited[i] && distance[i] != INT_MAX &&
                (current == -1 || distance[i] < distance[current]))
                current = i;
        }

        if (current == -1 || current == end)
            break;

        visited[current] = true;
        Cell cell = {current % game.columns, current / game.columns};

        for (Cell direction : directions)
        {
            if (current == start && !game.CanTurn(direction))
                continue;

            Cell next = game.Next(cell, direction);
            int index = game.Index(next);
            if (visited[index] || game.Occupied(next, true))
                continue;

            int cost = distance[current] + (weighted ? game.costs[index] : 1);
            if (cost < distance[index])
            {
                distance[index] = cost;
                previous[index] = current;
            }
        }
    }

    if (previous[end] == -1)
        return result;

    for (int cell = end; cell != start; cell = previous[cell])
    {
        result.steps.push_back({cell % game.columns, cell / game.columns});
        result.cost += game.costs[cell];
    }
    std::reverse(result.steps.begin(), result.steps.end());
    return result;
}

Route FindRoute(const Snake& game, Cell goal)
{
    return FindRoute(game, goal, true);
}
