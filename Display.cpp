#include "Snake.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>

const Color background = {16, 25, 33, 255};
const Color panel = {27, 40, 48, 255};
const Color muted = {183, 200, 205, 255};
const Color lime = {197, 242, 139, 255};
const Color trail = {76, 215, 247, 255};
const Color apple = {255, 108, 107, 255};
const Color powerColor = {254, 216, 105, 255};
const Color terrain[5] = {{31, 54, 65, 255}, {111, 72, 57, 255},
    {157, 84, 48, 255}, {187, 101, 40, 255}, {213, 126, 42, 255}};

void Snake::Input()
{
    if (IsKeyPressed(KEY_ONE))
        Start(9, 7);
    if (IsKeyPressed(KEY_TWO))
        Start(11, 8);
    if (IsKeyPressed(KEY_THREE))
        Start(17, 12);
    if (IsKeyPressed(KEY_F1))
        SetupDemo();
    if (IsKeyPressed(KEY_F2))
        SetupBlockedDemo();
    if (IsKeyPressed(KEY_R))
        Start(columns, rows);
    if (IsKeyPressed(KEY_SPACE) && !gameOver)
        paused = !paused;

    if (!paused && !gameOver)
    {
        if (IsKeyPressed(KEY_RIGHT))
            QueueTurn(directions[0]);
        if (IsKeyPressed(KEY_DOWN))
            QueueTurn(directions[1]);
        if (IsKeyPressed(KEY_LEFT))
            QueueTurn(directions[2]);
        if (IsKeyPressed(KEY_UP))
            QueueTurn(directions[3]);
    }
}

void Snake::Draw() const
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();
    int tile = std::min((width - 48) / columns, (height - 196) / rows);
    int boardX = (width - columns * tile) / 2;
    int boardY = 91 + (height - 196 - rows * tile) / 2;

    ClearBackground(background);
    DrawText("AI SNAKE", 24, 19, 28, RAYWHITE);
    DrawText("WEIGHTED GRID", 24, 52, 12, muted);
    DrawText(TextFormat("SCORE %02i", score), width / 2 - 66, 28, 23, RAYWHITE);
    DrawText(TextFormat("%i x %i", columns, rows), width / 2 - 64, 54, 14, muted);

    DrawRectangleRounded(Rectangle{(float)width - 187, 18, 163, 53}, 0.28f, 8, panel);
    if (IsAI())
    {
        DrawText(TextFormat("AI  %.1fs", std::ceil(aiTime * 10.0) / 10.0), width - 172, 28, 23, trail);
        DrawRectangle(width - 171, 58, (int)(130 * aiTime / 10.0), 3, trail);
    }
    else
        DrawText("HUMAN", width - 172, 31, 23, lime);

    DrawRectangle(boardX - 2, boardY - 2, columns * tile + 4, rows * tile + 4, muted);
    for (int y = 0; y < rows; y++)
    {
        for (int x = 0; x < columns; x++)
        {
            int px = boardX + x * tile;
            int py = boardY + y * tile;
            int cost = costs[Index({x, y})];
            DrawRectangle(px, py, tile, tile, background);
            DrawRectangle(px + 1, py + 1, tile - 2, tile - 2, terrain[cost - 1]);
            if (cost > 1)
                DrawText(TextFormat("%i", cost), px + 4, py + 3, 10, RAYWHITE);
        }
    }

    if (IsAI())
    {
        for (Cell cell : route.steps)
            DrawCircle(boardX + cell.x * tile + tile / 2, boardY + cell.y * tile + tile / 2, tile / 8.0f, trail);
    }

    if (fruit != missing)
    {
        int x = boardX + fruit.x * tile + tile / 2;
        int y = boardY + fruit.y * tile + tile / 2;
        DrawCircle(x, y + 1, tile * 0.28f, apple);
        DrawLineEx(Vector2{(float)x, y - tile * 0.20f}, Vector2{(float)x + 4, y - tile * 0.36f}, 3, lime);
    }

    if (power != missing)
    {
        float x = (float)(boardX + power.x * tile + tile / 2);
        float y = (float)(boardY + power.y * tile + tile / 2);
        float r = tile * 0.35f;
        DrawPoly(Vector2{x, y}, 4, r, 0, powerColor);
        DrawPolyLinesEx(Vector2{x, y}, 4, r, 0, 2, RAYWHITE);
        DrawText("AI", (int)x - 7, (int)y - 5, 11, background);
    }

    for (int i = (int)player.size() - 1; i >= 0; i--)
    {
        int x = boardX + player[i].x * tile;
        int y = boardY + player[i].y * tile;
        Color color = i == 0 ? (IsAI() ? trail : lime) : Color{105, 173, 114, 255};
        DrawRectangleRounded(Rectangle{(float)x + 3, (float)y + 3, (float)tile - 6, (float)tile - 6}, 0.26f, 6, color);
        if (i == 0)
        {
            int fx = x + tile / 2 + speed.x * tile / 5;
            int fy = y + tile / 2 + speed.y * tile / 5;
            int ox = speed.x == 0 ? tile / 6 : 0;
            int oy = speed.x != 0 ? tile / 6 : 0;
            DrawCircle(fx - ox, fy - oy, std::max(2, tile / 13), background);
            DrawCircle(fx + ox, fy + oy, std::max(2, tile / 13), background);
        }
    }

    int y = height - 88;
    DrawText("COST", 24, y + 2, 14, muted);
    for (int i = 0; i < 5; i++)
    {
        int x = 71 + i * 27;
        DrawRectangle(x, y, 23, 20, terrain[i]);
        DrawText(TextFormat("%i", i + 1), x + 7, y + 3, 14, RAYWHITE);
    }
    DrawCircle(220, y + 10, 6, apple);
    DrawText("Fruit", 232, y + 3, 14, muted);
    DrawPoly(Vector2{291, (float)y + 10}, 4, 9, 0, powerColor);
    DrawText("AI fruit", 304, y + 3, 14, muted);
    if (IsAI() && !route.steps.empty())
        DrawText(TextFormat("Last plan: %i %s / cost %i", (int)route.steps.size(), route.steps.size() == 1 ? "step" : "steps", route.cost), 400, y + 3, 14, trail);
    else if (IsAI() && target != missing)
        DrawText("No route: safe step, then replan", 400, y + 3, 14, trail);

    DrawText("Arrows: move   Space: pause   R: restart   1 / 2 / 3: grid size", 24, y + 31, 15, muted);
    DrawText("F1: AI demo   F2: blocked route demo   Esc: quit", 24, y + 56, 15, muted);

    if (paused || gameOver)
    {
        DrawRectangle(0, 77, width, height - 177, Fade(background, 0.86f));
        const char* title = paused ? "PAUSED" : (won ? "BOARD CLEARED!" : "GAME OVER");
        DrawText(title, (width - MeasureText(title, 46)) / 2, height / 2 - 42, 46, RAYWHITE);
        const char* help = paused ? "SPACE TO RESUME" : "R TO RESTART";
        DrawText(help, (width - MeasureText(help, 18)) / 2, height / 2 + 22, 18, lime);
    }
}

void Snake::Main(bool record)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 600, "AI Snake | Weighted Grid");
    SetWindowMinSize(660, 460);
    SetTargetFPS(60);
    Start(11, 8);

    if (record)
    {
        SetupDemo();
        QueueTurn(directions[0]);
    }

    int frame = 0;
    bool showedAI = false;
    while (!WindowShouldClose())
    {
        Input();
        if (record && showedAI && !IsAI())
        {
            for (Cell direction : directions)
            {
                Cell next = Next(player.front(), direction);
                if (CanTurn(direction) && !Occupied(next, next == fruit || next == power))
                {
                    QueueTurn(direction);
                    break;
                }
            }
        }
        Advance(record ? 1.0 / 60.0 : GetFrameTime());
        if (IsAI())
            showedAI = true;
        BeginDrawing();
        Draw();
        EndDrawing();

        if (record && frame > 0 && frame % 5 == 0)
            TakeScreenshot(TextFormat("capture/frame%04i.png", frame / 5 - 1));
        frame++;
        if (record && frame >= 751)
            break;
    }
    CloseWindow();
}
