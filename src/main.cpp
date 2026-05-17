#include "raylib.h"
#include "scenarios.h"


int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Simulation Menu");
    SetTargetFPS(60);

    auto runScenario = [&](int (*scenario)()) {
        int result = scenario();
        SetExitKey(KEY_ESCAPE);
        EnableCursor();

        if (result == 0) {
            SetWindowSize(screenWidth, screenHeight);
            SetWindowTitle("Simulation Menu");
        }

        return result;
    };

    while (!WindowShouldClose())
    {
        // Input handling
        if (IsKeyPressed(KEY_ONE) && runScenario(scenario1) != 0) break;
        if (IsKeyPressed(KEY_TWO) && runScenario(scenario2) != 0) break;
        if (IsKeyPressed(KEY_THREE) && runScenario(scenario3) != 0) break;
        if (IsKeyPressed(KEY_FOUR) && runScenario(scenario4) != 0) break;

        // Drawing
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Choose Simulation", 280, 80, 30, DARKGRAY);

        DrawText("1 - Cube Spring Pendulum", 260, 160, 20, GRAY);
        DrawText("2 - Cube Undergoing SHM", 260, 200, 20, GRAY);
        DrawText("3 - Projectile Motion", 260, 240, 20, GRAY);
        DrawText("4 - Physical Pendulum", 260, 280, 20, GRAY);

        DrawText("WASD to move horizontally, Space & LCtrl to move up/down", 10, screenHeight - 60, 20, LIGHTGRAY);

        DrawText("Press ESC to quit", 10, screenHeight - 30, 20, LIGHTGRAY);
        DrawText("Eren Kural", screenWidth-120, screenHeight - 30, 20, LIGHTGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
