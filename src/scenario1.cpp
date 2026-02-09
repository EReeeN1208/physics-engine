#include <cstdio>

#include "raylib.h"
#include "raymath.h"
#include "World.h"


//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------

inline Matrix ToRl(const glm::mat4& m)
{
    Matrix r;

    r.m0  = m[0][0]; r.m4  = m[1][0]; r.m8  = m[2][0]; r.m12 = m[3][0];
    r.m1  = m[0][1]; r.m5  = m[1][1]; r.m9  = m[2][1]; r.m13 = m[3][1];
    r.m2  = m[0][2]; r.m6  = m[1][2]; r.m10 = m[2][2]; r.m14 = m[3][2];
    r.m3  = m[0][3]; r.m7  = m[1][3]; r.m11 = m[2][3]; r.m15 = m[3][3];

    return r;
}

int scenario1()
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
    body.linearDamping = 0.9999;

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
                printf("dt: %f\n", dt);
                //dt = 0.001;

                cubeModel.transform = ToRl(body.transformMatrix);

                DrawModel(cubeModel, Vector3Zero(), 1.0f, SKYBLUE);
                vec3 springBodyPoint = body.getPointInWorldSpace(springLocalConnectionPoint);
                DrawCylinderEx({springBodyPoint.x, springBodyPoint.y, springBodyPoint.z}, {springAnchor.x, springAnchor.y, springAnchor.z}, 0.03, 0.03, 12, RED);

                DrawGrid(50, 1.0f);

                world.runPhysics(dt);

            EndMode3D();

            DrawRectangle( 10, 10, 320, 93, Fade(SKYBLUE, 0.5f));
            DrawRectangleLines( 10, 10, 320, 93, BLUE);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}