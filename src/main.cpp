

#include <cstdio>
#include <physics-engine/core.h>
#include <physics-engine/particle.h>
#include <physics-engine/force/ParticleForceGenerator.h>
#include <physics-engine/force/ParticleForceRegistry.h>

#include "raylib.h"

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------

void convertVec3(Vector3& raylibv3, physics_engine::Vector3& PEv3) {
    raylibv3.x = PEv3.x;
    raylibv3.y = PEv3.y;
    raylibv3.z = PEv3.z;
}

int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "raylib [core] example - 3d camera free");

    // Define the camera to look into our 3d world
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 10.0f, 10.0f, 10.0f }; // Camera position
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };      // Camera looking at point
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    camera.fovy = 60.0f;                                // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;             // Camera projection type

    Vector3 cubePosition = { 0.0f, 0.0f, 0.0f };
    Vector3 planePosition = { 0.0f, -5.0f, 0.0f };

    physics_engine::ParticleForceRegistry forceRegistry{};
    physics_engine::ParticleBuoyancy buoyancyForce{0.5, 1, planePosition.y};
    physics_engine::ParticleDrag dragForce{5, 15};


    physics_engine::Vector3 cube_initial_pos{0.0, 0.0, 0.0};
    physics_engine::Particle pCube{cube_initial_pos, 40, true};

    forceRegistry.add(&pCube, &buoyancyForce);
    forceRegistry.add(&pCube, &dragForce);

    Color oceanPlane = {50, 50, 160, 100};


    DisableCursor();                    // Limit cursor to relative movement inside the window

    SetTargetFPS(1000);            // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())        // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
        UpdateCamera(&camera, CAMERA_FREE);

        if (IsKeyPressed(KEY_Z)) camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);

            BeginMode3D(camera);
                forceRegistry.updateForces(GetFrameTime());




                pCube.integrate(GetFrameTime());

                //printf("\n\n");
                //pCube.netForceAccumulator.debugPrint();
                //pCube.acceleration.debugPrint();

                convertVec3(cubePosition, pCube.position);

                DrawCube(cubePosition, 1.0f, 1.0f, 1.0f, RED);
                DrawCubeWires(cubePosition, 1.0f, 1.0f, 1.0f, MAROON);
                DrawPlane(planePosition, {10, 10}, oceanPlane);

                DrawGrid(10, 1.0f);

            EndMode3D();

            DrawRectangle( 10, 10, 320, 93, Fade(SKYBLUE, 0.5f));
            DrawRectangleLines( 10, 10, 320, 93, BLUE);

            DrawText("Free camera default controls:", 20, 20, 10, BLACK);
            DrawText("- Mouse Wheel to Zoom in-out", 40, 40, 10, DARKGRAY);
            DrawText("- Mouse Wheel Pressed to Pan", 40, 60, 10, DARKGRAY);
            DrawText("- Z to zoom to (0, 0, 0)", 40, 80, 10, DARKGRAY);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}