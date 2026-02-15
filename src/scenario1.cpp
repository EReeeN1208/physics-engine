#include <cstdio>

#include "raylib.h"
#include "raymath.h"
#include "World.h"

#include "scenario_util.h"

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------



int scenario1()
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 1600;
    const int screenHeight = 900;

    InitWindow(screenWidth, screenHeight, "raylib [core] example - 3d camera free");

    // Define the camera to look into our 3d world
    Camera3D camera = { 0 };
    camera.position = (Vector3){ -25.0f, 10.0f, 25.0f }; // Camera position
    //camera.position = (Vector3){ 10.0f, 10.0f, 10.0f }; // Default camera position
    camera.target = (Vector3){ 0.0f, -2.0f, 0.0f };      // Camera looking at point
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    camera.fovy = 60.0f;                                // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;             // Camera projection typ

    float bodyMass = 10.0f;
    float bodyExtent = 1.0f;

    Mesh cubeMesh = GenMeshCube(bodyExtent, bodyExtent,bodyExtent);
    Model cubeModel = LoadModelFromMesh(cubeMesh);

    auto world = physics_engine::World();

    vec3 springAnchor = {0.0f, 15.0f, 0.0f};
    vec3 springLocalConnectionPoint {-0.5f, 0.5f, -0.5f};



    physics_engine::RigidBody body = physics_engine::RigidBody({7, 7, 7}, bodyMass, false);
    body.setInertiaTensor(mat3(0.1666f * bodyMass * (powf(bodyExtent, 2))));
    body.angularDamping = 0.999;
    body.linearDamping = 0.99995;

    physics_engine::AnchoredSpringForce spring_force = physics_engine::AnchoredSpringForce(springLocalConnectionPoint, springAnchor, 10, 10);
    physics_engine::GravityForce gravity_force = physics_engine::GravityForce({0, -9.81, 0});

    world.bodyRegistrations.push_back(&body);
    world.forceRegistry.add(&body, &spring_force);
    world.forceRegistry.add(&body, &gravity_force);

    DisableCursor();                    // Limit cursor to relative movement inside the window

    float dt = 0.002;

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

                dt = GetFrameTime();
                //printf("dt: %f\n", dt);
                //dt = 0.001;

                cubeModel.transform = MatToRl(body.transformMatrix);

                DrawModel(cubeModel, Vector3Zero(), 1.0f, SKYBLUE);
                vec3 springBodyPoint = body.getPointInWorldSpace(springLocalConnectionPoint);
                // DrawCylinderEx(Vec3ToRL(springBodyPoint), Vec3ToRL(springAnchor), 0.03, 0.03, 12, { 230, 41, 55, 127});
                drawSpring(springBodyPoint, springAnchor, 0.04, spring_force.restLength);


                drawGridCustom(20, 2.0f, 'a', 0.2f);

                world.runPhysics(dt);

                drawArrow(body.position, body.velocity, 1.0, BLUE);
                drawBodyArrows(body, body.getInverseMass());


            EndMode3D();

            DrawRectangle( 10, 10, 360, 118, Fade(SKYBLUE, 0.5f));
            DrawRectangleLines( 10, 10, 360, 118, BLUE);
            DrawText("Red: Spring", 20, 20, 10, BLACK);
            DrawText("Note: Force vectors are scaled such that Fnet = AccNet", 20, 40, 10, BLACK);

            DrawText("Orange: Force Components", 20, 65, 10, DARKGRAY);
            DrawText("Green: Net Force & Acceleration", 20, 85, 10, DARKGRAY);
            DrawText("Blue: Velocity", 20, 105, 10, DARKGRAY);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}