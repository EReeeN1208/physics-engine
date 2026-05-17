#include <cstdio>
#include <memory>

#include "raylib.h"
#include "raymath.h"
#include "World.h"

#include "scenario_util.h"

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------


int scenario3() {
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 1280;
    const int screenHeight = 720;

    SetWindowSize(screenWidth, screenHeight);
    SetWindowTitle("Projectile Motion");
    SetExitKey(KEY_NULL);

    // Define the camera to look into our 3d world
    Camera3D camera = { 0 };
    camera.position = (Vector3){-20.0f, 20.0f, 70.0f }; // Default camera position
    camera.target = (Vector3){ 10.0f, 5.0f, 0.0f };      // Camera looking at point
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    camera.fovy = 60.0f;                                // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;             // Camera projection typ

    float bodyMass = 5.0f;
    float bodyExtent = 1.0f;

    vec3 initialPos = {-50, 0, 0};
    vec3 initialVel = {50, 30, 0};

    Mesh sphereMesh = GenMeshSphere(bodyExtent, 12,24);

    auto world = physics_engine::World();

    struct Projectile {
        physics_engine::RigidBody body;
        Model model;
    };

    std::vector<std::unique_ptr<Projectile>> projectiles;
    physics_engine::GravityForce gravity_force = physics_engine::GravityForce({0, -9.81, 0});
    physics_engine::DragForce dragForce = physics_engine::DragForce(0.0f, 0.00596f);

    DisableCursor();                    // Limit cursor to relative movement inside the window

    float dt = 0.002;

    SetTargetFPS(1000);
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())        // Detect window close button or ESC key
    {
        if (IsKeyPressed(KEY_ESCAPE)) {
            return 0;
        }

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

                dt = GetFrameTime();
                //printf("dt: %f\n", dt);
                //dt = 0.001;

                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    auto p = std::make_unique<Projectile>(
                        Projectile{
                            physics_engine::RigidBody(initialPos,initialVel, bodyMass, false),
                            LoadModelFromMesh(sphereMesh)
                        }
                    );

                    p->body.setInertiaTensor(mat3(0.1666f * bodyMass * bodyExtent * bodyExtent));
                    p->body.angularDamping = 1.0f;
                    p->body.linearDamping = 1.0f;

                    world.bodyRegistrations.push_back(&p->body);
                    world.forceRegistry.add(&p->body, &gravity_force);
                    world.forceRegistry.add(&p->body, &dragForce);

                    projectiles.push_back(std::move(p));
                }


                world.startFrame();
                world.runPhysics(dt);



                for (auto& projectile : projectiles) {
                    projectile->model.transform = MatToRl(projectile->body.transformMatrix);
                    DrawModel(projectile->model, Vector3Zero(), 1.0f, DARKBLUE);

                    drawArrow(projectile->body.position, projectile->body.velocity, 1.0, BLUE);
                    drawBodyArrows(projectile->body, projectile->body.getInverseMass());
                }

                DrawCylinderEx(Vec3ToRL(initialPos), Vec3ToRL(initialPos + (initialVel / 10.0f)), 2.0f, 2.0f, 16, RED);

                drawGridCustom(30, 5.0f, 'a', 0.2f);

            EndMode3D();

            DrawRectangle( 10, 10, 720, 128, Fade(SKYBLUE, 0.5f));
            DrawRectangleLines( 10, 10, 720, 128, BLUE);
            DrawText("Left click to launch cannonball!", 20, 20, 20, BLACK);
            DrawText("Force vectors are scaled such that Fnet = AccNet", 20, 40, 20, BLACK);

            DrawText("Orange: Force Components (Drag, G)", 20, 65, 20, DARKGRAY);
            DrawText("Green: Net Force & Acceleration", 20, 85, 20, DARKGRAY);
            DrawText("Blue: Velocity", 20, 105, 20, DARKGRAY);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------

    return 1;
}
