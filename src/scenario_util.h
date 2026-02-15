//
// Created by erenk on 2/15/2026.
//

#ifndef SCENARIOUTIL_H
#define SCENARIOUTIL_H

#endif //SCENARIOUTIL_H

#include "raylib.h"
#include "raymath.h"
#include "World.h"

Matrix MatToRl(const glm::mat4& m);

Vector3 Vec3ToRL(const glm::vec3& v);

void drawArrow(vec3 origin, vec3 arrowVector, float lengthCoefficient, Color arrowColor);

void drawSpring(vec3 start, vec3 end, float radius, float restLength);

void drawBodyArrows(physics_engine::RigidBody &body, float lengthCoefficient);

void drawGridCustom(int slices, float spacing, char axis, float alpha);