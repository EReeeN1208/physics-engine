

#include <cstdio>
#include <physics-engine/core.h>
#include <physics-engine/particle.h>
#include <physics-engine/force/ParticleForceGenerator.h>
#include <physics-engine/force/ParticleForceRegistry.h>

#include "raylib.h"
#include "physics-engine/ParticleWorld.h"
#include "physics-engine/contact/ParticleLink.h"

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
    const int screenWidth = 1200;
    const int screenHeight = 675;

    InitWindow(screenWidth, screenHeight, "raylib [core] example - 3d camera free");

    // Define the camera to look into our 3d world
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 10.0f, 10.0f, 10.0f }; // Camera position
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };      // Camera looking at point
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    camera.fovy = 60.0f;                                // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;             // Camera projection type

    Vector3 buoyancyCube = { 0.0f, 0.0f, 0.0f };
    Vector3 springCube = { 0.0f, 0.0f, 0.0f };
    Vector3 springCube2 = { 0.0f, 0.0f, 0.0f };
    Vector3 planePosition = { 0.0f, -5.0f, 0.0f };

    physics_engine::ParticleWorld world(1000, 0);

    //physics_engine::ParticleForceRegistry forceRegistry{};
    physics_engine::ParticleBuoyancy buoyancyForce{0.5, 1, planePosition.y};

    physics_engine::Vector3 springAnchor{10.0, 12.0, 5.0};
    physics_engine::Vector3 cubeInitialPos{0.0, 5.0, 0.0};
    physics_engine::Vector3 cubeInitialPos2{0.0, 10.0, 0.0};


    physics_engine::ParticleAnchoredSpring springForce {&springAnchor, 40, 5};
    physics_engine::ParticleDrag dragForceWater{5, 15};
    physics_engine::ParticleDrag dragForceAir{0.02, 0.67};


    physics_engine::Particle pCubeBuoyancy{cubeInitialPos, 10, true};
    physics_engine::Particle pCubeSpring{cubeInitialPos, 20, true};
    physics_engine::Particle pCubeSpring2{cubeInitialPos2, 20, true};

    world.particles.push_back(&pCubeBuoyancy);
    world.particles.push_back(&pCubeSpring);
    world.particles.push_back(&pCubeSpring2);


    world.forceRegistry.add(&pCubeBuoyancy, &buoyancyForce);
    world.forceRegistry.add(&pCubeBuoyancy, &dragForceWater);

    world.forceRegistry.add(&pCubeSpring, &springForce);
    world.forceRegistry.add(&pCubeSpring, &dragForceAir);

    world.forceRegistry.add(&pCubeSpring2, &dragForceAir);

    bool a = false;
    if (a) {
        physics_engine::ParticleCable cable(&pCubeSpring, &pCubeSpring2, 10, 0.5);
        world.contactGenerators.push_back(&cable);
    } else {
        physics_engine::ParticleRod rodA(&pCubeSpring, &pCubeSpring2, 5);
        physics_engine::ParticleRod rodB(&pCubeSpring2, &pCubeSpring, 5);
        world.contactGenerators.push_back(&rodA);
        world.contactGenerators.push_back(&rodB);
    }

    Color oceanPlane = {50, 50, 160, 100};


    DisableCursor();                    // Limit cursor to relative movement inside the window

    float dt = 0.0008;

    SetTargetFPS(1000);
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
                world.startFrame();

                //dt = GetFrameTime();


                convertVec3(buoyancyCube, pCubeBuoyancy.position);
                convertVec3(springCube, pCubeSpring.position);
                convertVec3(springCube2, pCubeSpring2.position);

                DrawCube(buoyancyCube, 1.0f, 1.0f, 1.0f, RED);
                DrawCubeWires(buoyancyCube, 1.0f, 1.0f, 1.0f, MAROON);

                DrawCube(springCube, 1.0f, 1.0f, 1.0f, BLUE);
                DrawCubeWires(springCube, 1.0f, 1.0f, 1.0f, DARKBLUE);

                DrawCube(springCube2, 1.0f, 1.0f, 1.0f, BLUE);
                DrawCubeWires(springCube2, 1.0f, 1.0f, 1.0f, DARKBLUE);

                DrawCylinderEx(springCube, {springAnchor.x, springAnchor.y, springAnchor.z}, 0.1, 0.1, 6, SKYBLUE);


                DrawPlane(planePosition, {30, 30}, oceanPlane);

                //DrawGrid(10, 1.0f);


                world.runPhysics(dt);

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