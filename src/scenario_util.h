//
// Created by erenk on 2/15/2026.
//

#ifndef SCENARIOUTIL_H
#define SCENARIOUTIL_H

#endif //SCENARIOUTIL_H

#include "raylib.h"
#include "raymath.h"
#include "World.h"


#define CUSTOM_CAMERA_MOVE_SPEED                               (5.4f / 8.0f)      // Units per second
#define CUSTOM_CAMERA_ROTATION_SPEED                           0.03f
#define CUSTOM_CAMERA_PAN_SPEED                                0.2f

// Camera mouse movement sensitivity
#define CUSTOM_CAMERA_MOUSE_MOVE_SENSITIVITY                   (0.003f / 2.0f)

// Camera orbital speed in CAMERA_ORBITAL mode
#define CUSTOM_CAMERA_ORBITAL_SPEED                            0.5f       // Radians per second

Matrix MatToRl(const glm::mat4& m);

Vector3 Vec3ToRL(const glm::vec3& v);

void drawArrow(vec3 origin, vec3 arrowVector, float lengthCoefficient, Color arrowColor);

void drawSpring(vec3 start, vec3 end, float radius, float restLength);

void drawBodyArrows(physics_engine::RigidBody &body, float lengthCoefficient);

void drawGridCustom(int slices, float spacing, char axis, float alpha);

void UpdateCameraCustom(Camera *camera, int mode);