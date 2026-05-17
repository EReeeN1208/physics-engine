//
// Created by erenk on 2/15/2026.
//

#include "scenario_util.h"

#include <rcamera.h>

#include "rlgl.h"


Matrix MatToRl(const glm::mat4 &m) {
    Matrix r;

    r.m0  = m[0][0]; r.m4  = m[1][0]; r.m8  = m[2][0]; r.m12 = m[3][0];
    r.m1  = m[0][1]; r.m5  = m[1][1]; r.m9  = m[2][1]; r.m13 = m[3][1];
    r.m2  = m[0][2]; r.m6  = m[1][2]; r.m10 = m[2][2]; r.m14 = m[3][2];
    r.m3  = m[0][3]; r.m7  = m[1][3]; r.m11 = m[2][3]; r.m15 = m[3][3];

    return r;
}

Vector3 Vec3ToRL(const glm::vec3 &v) {
    return {v.x, v.y, v.z};
}

void drawArrow(vec3 origin, vec3 arrowVector, float lengthCoefficient, Color arrowColor) {


    //    arrowVector *= lengthCoefficient;
    arrowVector *= lengthCoefficient;


    vec3 norm = glm::normalize(arrowVector);

    arrowVector += origin;

    vec3 arrowHeadStart = arrowVector - 0.5f * norm;
    //arrowHeadStart *= lengthCoefficient;

    float rSmall = 0.09 * sqrtf(lengthCoefficient);
    rSmall < 0.06 ? rSmall = 0.06 : rSmall;


    DrawCylinderEx(Vec3ToRL(arrowHeadStart), Vec3ToRL(arrowVector), 0.2, rSmall, 12, arrowColor);
    arrowColor.a *= 0.6;
    DrawCylinderEx(Vec3ToRL(origin), Vec3ToRL(arrowVector), rSmall, rSmall, 12, arrowColor);

}

void drawSpring(vec3 start, vec3 end, float radius, float restLength) {
    Color springColor = RED;

    int subdivisions = restLength / 1;

    subdivisions < 5 ? subdivisions = 5 : subdivisions;

    glm::vec3 direction = end - start;
    float totalLength = glm::length(direction);
    if (totalLength <= 0.0f) return;

    glm::vec3 dirNorm = direction / totalLength;
    float segmentLength = totalLength / subdivisions;

    for (int i = 0; i < subdivisions; ++i) {
        // draw only even segments (filled / blank alternating)
        if (i % 2 != 0) continue;

        glm::vec3 segStart = start + dirNorm * (segmentLength * i);
        glm::vec3 segEnd   = start + dirNorm * (segmentLength * (i + 1));

        DrawCylinderEx(Vec3ToRL(segStart),Vec3ToRL(segEnd),radius,radius,12,springColor
        );
    }

    springColor.a *= 0.4;

    DrawCylinderEx(Vec3ToRL(start), Vec3ToRL(end), radius/2, radius/2, 12, springColor);

}

void drawBodyArrows(physics_engine::RigidBody &body, float lengthCoefficient) {

    for (const auto forceComponent : body.forceComponents) {
        drawArrow(forceComponent.forceWorldPoint, forceComponent.forceComponent, lengthCoefficient, ORANGE);
    }

    drawArrow(body.netForce.forceWorldPoint, body.netForce.forceComponent, lengthCoefficient, GREEN);
}

void drawGridCustom(int slices, float spacing, char axis, float alpha) {
    int halfSlices = slices/2;

    rlBegin(RL_LINES);
    for (int i = -halfSlices; i <= halfSlices; i++)
    {
        if (i == 0)
        {
            rlColor4f(0.5f, 0.5f, 0.5f, alpha);
        }
        else
        {
            rlColor4f(0.75f, 0.75f, 0.75f, alpha);
        }

        switch (axis) {
            default: {
                rlVertex3f(0.0f, (float)i*spacing, (float)-halfSlices*spacing);
                rlVertex3f(0.0f, (float)i*spacing, (float)halfSlices*spacing);

                rlVertex3f(0.0f, (float)-halfSlices*spacing, (float)i*spacing);
                rlVertex3f( 0.0f, (float)halfSlices*spacing,(float)i*spacing);

                rlVertex3f((float)i*spacing, 0.0f, (float)-halfSlices*spacing);
                rlVertex3f((float)i*spacing, 0.0f, (float)halfSlices*spacing);

                rlVertex3f((float)-halfSlices*spacing, 0.0f, (float)i*spacing);
                rlVertex3f((float)halfSlices*spacing, 0.0f, (float)i*spacing);

                rlVertex3f((float)i*spacing, (float)-halfSlices*spacing, 0.0f);
                rlVertex3f((float)i*spacing, (float)halfSlices*spacing, 0.0f);

                rlVertex3f((float)-halfSlices*spacing, (float)i*spacing, 0.0f);
                rlVertex3f((float)halfSlices*spacing,  (float)i*spacing, 0.0f);

                break;
            }
            case 'x': {
                rlVertex3f(0.0f, (float)i*spacing, (float)-halfSlices*spacing);
                rlVertex3f(0.0f, (float)i*spacing, (float)halfSlices*spacing);

                rlVertex3f(0.0f, (float)-halfSlices*spacing, (float)i*spacing);
                rlVertex3f( 0.0f, (float)halfSlices*spacing,(float)i*spacing);
                break;
            }
            case 'y': {
                rlVertex3f((float)i*spacing, 0.0f, (float)-halfSlices*spacing);
                rlVertex3f((float)i*spacing, 0.0f, (float)halfSlices*spacing);

                rlVertex3f((float)-halfSlices*spacing, 0.0f, (float)i*spacing);
                rlVertex3f((float)halfSlices*spacing, 0.0f, (float)i*spacing);
                break;
            }
            case 'z': {
                rlVertex3f((float)i*spacing, (float)-halfSlices*spacing, 0.0f);
                rlVertex3f((float)i*spacing, (float)halfSlices*spacing, 0.0f);

                rlVertex3f((float)-halfSlices*spacing, (float)i*spacing, 0.0f);
                rlVertex3f((float)halfSlices*spacing,  (float)i*spacing, 0.0f);
                break;
            }
        }
    }
    rlEnd();
}
void UpdateCameraCustom(Camera *camera, int mode)
{
    Vector2 mousePositionDelta = GetMouseDelta();

    bool moveInWorldPlane = ((mode == CAMERA_FIRST_PERSON) || (mode == CAMERA_THIRD_PERSON));
    bool rotateAroundTarget = ((mode == CAMERA_THIRD_PERSON) || (mode == CAMERA_ORBITAL));
    bool lockView = ((mode == CAMERA_FREE) || (mode == CAMERA_FIRST_PERSON) || (mode == CAMERA_THIRD_PERSON) || (mode == CAMERA_ORBITAL));
    bool rotateUp = false;

    // Camera speeds based on frame time
    float cameraMoveSpeed = CUSTOM_CAMERA_MOVE_SPEED*GetFrameTime();
    float cameraRotationSpeed = CUSTOM_CAMERA_ROTATION_SPEED*GetFrameTime();
    float cameraPanSpeed = CUSTOM_CAMERA_PAN_SPEED*GetFrameTime();
    float cameraOrbitalSpeed = CUSTOM_CAMERA_ORBITAL_SPEED*GetFrameTime();

    if (mode == CAMERA_CUSTOM) {}
    else if (mode == CAMERA_ORBITAL)
    {
        // Orbital can just orbit
        Matrix rotation = MatrixRotate(GetCameraUp(camera), cameraOrbitalSpeed);
        Vector3 view = Vector3Subtract(camera->position, camera->target);
        view = Vector3Transform(view, rotation);
        camera->position = Vector3Add(camera->target, view);
    }
    else
    {
        // Camera rotation
        if (IsKeyDown(KEY_DOWN)) CameraPitch(camera, -cameraRotationSpeed, lockView, rotateAroundTarget, rotateUp);
        if (IsKeyDown(KEY_UP)) CameraPitch(camera, cameraRotationSpeed, lockView, rotateAroundTarget, rotateUp);
        if (IsKeyDown(KEY_RIGHT)) CameraYaw(camera, -cameraRotationSpeed, rotateAroundTarget);
        if (IsKeyDown(KEY_LEFT)) CameraYaw(camera, cameraRotationSpeed, rotateAroundTarget);
        if (IsKeyDown(KEY_Q)) CameraRoll(camera, -cameraRotationSpeed);
        if (IsKeyDown(KEY_E)) CameraRoll(camera, cameraRotationSpeed);

        // Camera movement
        // Camera pan (for CAMERA_FREE)
        if ((mode == CAMERA_FREE) && (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)))
        {
            const Vector2 mouseDelta = GetMouseDelta();
            if (mouseDelta.x > 0.0f) CameraMoveRight(camera, cameraPanSpeed, moveInWorldPlane);
            if (mouseDelta.x < 0.0f) CameraMoveRight(camera, -cameraPanSpeed, moveInWorldPlane);
            if (mouseDelta.y > 0.0f) CameraMoveUp(camera, -cameraPanSpeed);
            if (mouseDelta.y < 0.0f) CameraMoveUp(camera, cameraPanSpeed);
        }
        else
        {
            // Mouse support
            CameraYaw(camera, -mousePositionDelta.x*CUSTOM_CAMERA_MOUSE_MOVE_SENSITIVITY, rotateAroundTarget);
            CameraPitch(camera, -mousePositionDelta.y*CUSTOM_CAMERA_MOUSE_MOVE_SENSITIVITY, lockView, rotateAroundTarget, rotateUp);
        }

        // Keyboard support
        if (IsKeyDown(KEY_W)) CameraMoveForward(camera, cameraMoveSpeed, moveInWorldPlane);
        if (IsKeyDown(KEY_A)) CameraMoveRight(camera, -cameraMoveSpeed, moveInWorldPlane);
        if (IsKeyDown(KEY_S)) CameraMoveForward(camera, -cameraMoveSpeed, moveInWorldPlane);
        if (IsKeyDown(KEY_D)) CameraMoveRight(camera, cameraMoveSpeed, moveInWorldPlane);

        // Gamepad movement
        if (IsGamepadAvailable(0))
        {
            // Gamepad controller support
            CameraYaw(camera, -(GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_X)*2)*CUSTOM_CAMERA_MOUSE_MOVE_SENSITIVITY, rotateAroundTarget);
            CameraPitch(camera, -(GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_Y)*2)*CUSTOM_CAMERA_MOUSE_MOVE_SENSITIVITY, lockView, rotateAroundTarget, rotateUp);

            if (GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y) <= -0.25f) CameraMoveForward(camera, cameraMoveSpeed, moveInWorldPlane);
            if (GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X) <= -0.25f) CameraMoveRight(camera, -cameraMoveSpeed, moveInWorldPlane);
            if (GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y) >= 0.25f) CameraMoveForward(camera, -cameraMoveSpeed, moveInWorldPlane);
            if (GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X) >= 0.25f) CameraMoveRight(camera, cameraMoveSpeed, moveInWorldPlane);
        }

        if (mode == CAMERA_FREE)
        {
            if (IsKeyDown(KEY_SPACE)) CameraMoveUp(camera, cameraMoveSpeed);
            if (IsKeyDown(KEY_LEFT_CONTROL)) CameraMoveUp(camera, -cameraMoveSpeed);
        }
    }

    if ((mode == CAMERA_THIRD_PERSON) || (mode == CAMERA_ORBITAL) || (mode == CAMERA_FREE))
    {
        // Zoom target distance
        CameraMoveToTarget(camera, -GetMouseWheelMove());
        if (IsKeyPressed(KEY_KP_SUBTRACT)) CameraMoveToTarget(camera, 2.0f);
        if (IsKeyPressed(KEY_KP_ADD)) CameraMoveToTarget(camera, -2.0f);
    }
}