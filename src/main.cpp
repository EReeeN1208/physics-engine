#include "raylib.h"
#include "scenarios.h"


int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Simulation Menu");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // Input handling
        if (IsKeyPressed(KEY_ONE))   scenario1();
        if (IsKeyPressed(KEY_TWO))   scenario2();
        if (IsKeyPressed(KEY_THREE)) scenario3();

        // Drawing
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Choose Simulation", 280, 80, 30, DARKGRAY);

        DrawText("1 - Cube Spring Pendulum", 260, 160, 20, GRAY);
        DrawText("2 - Cube Undergoing SHM", 260, 200, 20, GRAY);
        DrawText("3 - Projectile Motion", 260, 240, 20, GRAY);

        DrawText("WASD to move horizontally, Space & LCtrl to move up/down", 10, screenHeight - 60, 20, LIGHTGRAY);

        DrawText("Press ESC to quit", 10, screenHeight - 30, 20, LIGHTGRAY);
        DrawText("Eren Kural", screenWidth-120, screenHeight - 30, 20, LIGHTGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
