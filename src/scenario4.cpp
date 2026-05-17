#include <cstdio>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/quaternion.hpp>

#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
#include "World.h"

#include "scenario_util.h"

static void drawSmallArrow(vec3 origin, vec3 arrowVector, float lengthCoefficient, Color arrowColor) {
    arrowVector *= lengthCoefficient;
    float arrowLength = glm::length(arrowVector);
    if (arrowLength <= 0.000001f) return;

    vec3 norm = glm::normalize(arrowVector);
    vec3 arrowTip = origin + arrowVector;
    vec3 arrowHeadStart = arrowTip - glm::min(0.024f, arrowLength * 0.35f) * norm;

    float radius = 0.006f;
    float headRadius = 0.012f;

    DrawCylinderEx(Vec3ToRL(arrowHeadStart), Vec3ToRL(arrowTip), headRadius, radius, 8, arrowColor);
    arrowColor.a *= 0.6f;
    DrawCylinderEx(Vec3ToRL(origin), Vec3ToRL(arrowTip), radius, radius, 8, arrowColor);
}

static void drawSmallBodyArrows(physics_engine::RigidBody &body, float lengthCoefficient) {
    for (const auto forceComponent : body.forceComponents) {
        drawSmallArrow(forceComponent.forceWorldPoint, forceComponent.forceComponent, lengthCoefficient, ORANGE);
    }

    drawSmallArrow(body.netForce.forceWorldPoint, body.netForce.forceComponent, lengthCoefficient, GREEN);
}

int scenario4() {
    const int screenWidth = 1280;
    const int screenHeight = 720;

    SetWindowSize(screenWidth, screenHeight);
    SetWindowTitle("Physical Pendulum");
    SetExitKey(KEY_NULL);

    Camera3D camera = { 0 };
    camera.position = (Vector3){ -0.9f, 0.25f, 1.1f };
    camera.target = (Vector3){ 0.08f, -0.55f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    constexpr float blockMass = 0.05683f;
    constexpr float blockHeight = 0.217f;
    constexpr float blockWidth = 0.024f;
    constexpr float blockLength = 0.024f;
    constexpr float stringLength = 0.64f;
    constexpr float releaseAngleDeg = 10.0f;
    constexpr float springConstant = 2000.0f;

    Mesh blockMesh = GenMeshCube(blockWidth, blockHeight, blockLength);
    Model blockModel = LoadModelFromMesh(blockMesh);

    auto world = physics_engine::World();

    vec3 springAnchor = {0.0f, 0.0f, 0.0f};
    vec3 springLocalConnectionPoint = {0.0f, blockHeight * 0.5f, 0.0f};

    float releaseAngleRad = releaseAngleDeg * DEG2RAD;
    vec3 springDirection = {
        sinf(releaseAngleRad),
        -cosf(releaseAngleRad),
        0.0f
    };

    physics_engine::RigidBody body = physics_engine::RigidBody(
        springAnchor + springDirection * stringLength,
        blockMass,
        false
    );

    body.orientation = glm::angleAxis(releaseAngleRad, vec3 {0.0f, 0.0f, 1.0f});
    body.position -= body.orientation * springLocalConnectionPoint;

    body.setInertiaTensor(mat3(
        (1.0f / 12.0f) * blockMass * (blockHeight * blockHeight + blockLength * blockLength), 0.0f, 0.0f,
        0.0f, (1.0f / 12.0f) * blockMass * (blockWidth * blockWidth + blockLength * blockLength), 0.0f,
        0.0f, 0.0f, (1.0f / 12.0f) * blockMass * (blockWidth * blockWidth + blockHeight * blockHeight)
    ));
    body.angularDamping = 0.99999f;
    body.linearDamping = 0.99999f;

    physics_engine::AnchoredSpringForce spring_force = physics_engine::AnchoredSpringForce(
        springLocalConnectionPoint,
        springAnchor,
        springConstant,
        stringLength
    );
    physics_engine::GravityForce gravity_force = physics_engine::GravityForce({0, -9.81f, 0});

    world.bodyRegistrations.push_back(&body);
    world.forceRegistry.add(&body, &spring_force);
    world.forceRegistry.add(&body, &gravity_force);

    DisableCursor();

    SetTargetFPS(1000);

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_ESCAPE)) {
            return 0;
        }

        UpdateCameraCustom(&camera, CAMERA_FREE);

        if (IsKeyPressed(KEY_Z)) camera.target = (Vector3){ 0.0f, -0.4f, 0.0f };

        BeginDrawing();

            ClearBackground(RAYWHITE);

            BeginMode3D(camera);

                float dt = GetFrameTime();

                world.startFrame();
                world.runPhysics(dt);

                blockModel.transform = MatToRl(body.transformMatrix);
                DrawModel(blockModel, Vector3Zero(), 1.0f, Fade(SKYBLUE, 0.7f));
                DrawModelWires(blockModel, Vector3Zero(), 1.0f, Fade(DARKBLUE, 0.7f));

                vec3 springBodyPoint = body.getPointInWorldSpace(springLocalConnectionPoint);
                drawSpring(springBodyPoint, springAnchor, 0.004f, spring_force.restLength);

                DrawSphere(Vec3ToRL(springAnchor), 0.012f, DARKGRAY);
                DrawCylinderEx(
                    (Vector3){ -0.12f, 0.0f, 0.0f },
                    (Vector3){ 0.12f, 0.0f, 0.0f },
                    0.006f,
                    0.006f,
                    12,
                    LIGHTGRAY
                );

                drawGridCustom(12, 0.1f, 'z', 0.25f);

                rlDrawRenderBatchActive();
                rlDisableDepthTest();
                    drawSmallArrow(body.position, body.velocity, 0.05f, BLUE);
                    drawSmallBodyArrows(body, body.getInverseMass() * 0.05f);
                rlDrawRenderBatchActive();
                rlEnableDepthTest();

            EndMode3D();

            DrawRectangle( 10, 10, 760, 148, Fade(SKYBLUE, 0.5f));
            DrawRectangleLines( 10, 10, 760, 148, BLUE);
            DrawText("Physical pendulum: 56.83 g rectangular prism released at 12 degrees", 20, 20, 20, BLACK);
            DrawText("Block: 2.4cm * 21.7cm * 2.4cm. Anchor-string length: 64cm", 20, 40, 20, BLACK);
            DrawText("Force vectors are scaled such that Fnet = AccNet", 20, 60, 20, BLACK);

            DrawText("Orange: Force Components (G, Tension)", 20, 85, 20, DARKGRAY);
            DrawText("Green: Net Force & Acceleration", 20, 105, 20, DARKGRAY);
            DrawText("Blue: Velocity", 20, 125, 20, DARKGRAY);

        EndDrawing();
    }

    return 1;
}
