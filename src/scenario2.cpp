#include <cstdio>

#include "raylib.h"
#include "raymath.h"
#include "World.h"

#include "scenario_util.h"

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------



int scenario2() {
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 1280;
    const int screenHeight = 720;

    SetWindowSize(screenWidth, screenHeight);
    SetWindowTitle("Cube Undergoing SHM");
    SetExitKey(KEY_NULL);

    // Define the camera to look into our 3d world
    Camera3D camera = { 0 };
    camera.position = (Vector3){0.0f, 0.0f, 20.0f }; // Default camera position
    camera.target = (Vector3){ 0.0f, -2.0f, 0.0f };      // Camera looking at point
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    camera.fovy = 60.0f;                                // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;             // Camera projection typ

    float bodyMass = 5.0f;
    float bodyExtent = 1.0f;

    Mesh cubeMesh = GenMeshCube(bodyExtent, bodyExtent,bodyExtent);
    Model cubeModel = LoadModelFromMesh(cubeMesh);

    auto world = physics_engine::World();

    vec3 springAnchor = {-20.0f, 0.0f, 0.0f};
    vec3 springLocalConnectionPoint {0.0f, 0.0f, 0.0f};

    physics_engine::RigidBody body = physics_engine::RigidBody({10, 0, 0}, bodyMass, false);
    body.setInertiaTensor(mat3(0.1666f * bodyMass * (powf(bodyExtent, 2))));
    body.angularDamping = 1.0;
    body.linearDamping = 1.0;

    physics_engine::AnchoredSpringForce spring_force = physics_engine::AnchoredSpringForce(springLocalConnectionPoint, springAnchor, 15, 20);

    world.bodyRegistrations.push_back(&body);
    world.forceRegistry.add(&body, &spring_force);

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

                world.startFrame();
                world.runPhysics(dt);

                cubeModel.transform = MatToRl(body.transformMatrix);
                DrawModel(cubeModel, Vector3Zero(), 1.0f, SKYBLUE);
                DrawModelWires(cubeModel, Vector3Zero(), 1.0f, DARKBLUE);

                vec3 springBodyPoint = body.getPointInWorldSpace(springLocalConnectionPoint);
                drawSpring(springBodyPoint, springAnchor, 0.05, spring_force.restLength);

                drawGridCustom(20, 2.0f, 'a', 0.2f);

                drawArrow(body.position, body.velocity, 1.0, BLUE);
                drawBodyArrows(body, body.getInverseMass());

                DrawCylinderEx({10, -5, 0}, {10, 5, 0}, 0.1, 0.1, 12, LIGHTGRAY);
                DrawCylinderEx({-10, -5, 0}, {-10, 5, 0}, 0.1, 0.1, 12, LIGHTGRAY);


            EndMode3D();

            DrawRectangle( 10, 10, 720, 148, Fade(SKYBLUE, 0.5f));
            DrawRectangleLines( 10, 10, 720, 148, BLUE);
            DrawText("Red: Hookean Spring", 20, 20, 20, BLACK);
            DrawText("Force vectors are scaled such that Fnet = AccNet", 20, 40, 20, BLACK);

            DrawText("Orange: Force Components (Spring)", 20, 65, 20, DARKGRAY);
            DrawText("Green: Net Force & Acceleration", 20, 85, 20, DARKGRAY);
            DrawText("Blue: Velocity", 20, 105, 20, DARKGRAY);
            DrawText("The only force affecting the object is spring force.", 20, 125, 20, DARKGRAY);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------

    return 1;
}
