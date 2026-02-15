//
// Created by erenk on 2/2/2026.
//

#include "ForceGenerator.h"

#include <cstdio>

using namespace physics_engine;
using namespace glm;

GravityForce::GravityForce(const vec3 &gravity) {
    this->gravity = gravity;
}

void GravityForce::updateForce(RigidBody *body, float dt) {
    // body has infinite mass if inverseMass == 0 (1/inf = 0)
    if (body->getInverseMass() == 0) return;

    body->addForce(gravity * body->getMass());
}

DragForce::DragForce(float k1, float k2) {
    this->k1 = k1;
    this->k2 = k2;
}

void DragForce::updateForce(RigidBody *body, float dt) {
    float magnitude = glm::length(body->velocity);
    vec3 dragForce = body->velocity * k1 + (body->velocity * magnitude * k2);
    body->addForce(-dragForce);
}

SpringForce::SpringForce(const vec3 &localConnectionPoint, const vec3 &otherConnectionPoint, RigidBody *other,
                         float springConstant, float restLength) {
    this->localConnectionPoint = localConnectionPoint;
    this->otherConnectionPoint = otherConnectionPoint;
    this->other = other;
    this->springConstant = springConstant;
    this->restLength = restLength;
}

void SpringForce::updateForce(RigidBody *body, float dt) {
    vec3 localConnectionPtWorld = body->getPointInWorldSpace(localConnectionPoint);
    vec3 otherConnectionPtWorld = other->getPointInWorldSpace(otherConnectionPoint);

    vec3 dist = localConnectionPtWorld - otherConnectionPtWorld;

    float springDisplacement = fabsf(length(dist) - restLength);

    vec3 force = normalize(dist); //get direction of force
    force *= (-springDisplacement * springConstant); // multiply direction by magnitude
    body->addForceAtWorldPoint(force, localConnectionPtWorld);
}

AnchoredSpringForce::AnchoredSpringForce(const vec3 &localConnectionPoint, const vec3 &anchorPoint,
    float springConstant, float restLength) {
    this->localConnectionPoint = localConnectionPoint;
    this->anchorPoint = anchorPoint;
    this->springConstant = springConstant;
    this->restLength = restLength;
}

void AnchoredSpringForce::updateForce(RigidBody *body, float dt) {
    vec3 localConnectionPtWorld = body->getPointInWorldSpace(localConnectionPoint);
    vec3 anchorPointWorld = anchorPoint;

    //printf("%f, %f, %f\n", localConnectionPtWorld.x, localConnectionPtWorld.y, localConnectionPtWorld.z);
    //printf("%f, %f, %f\n", anchorPointWorld.x, anchorPointWorld.y, anchorPointWorld.z);

    vec3 dist = localConnectionPtWorld - anchorPointWorld;

    //float springDisplacement = fabsf(length(dist) - restLength);
    float springDisplacement = length(dist) - restLength;

    vec3 force = normalize(dist); //get direction of force
    force *= (-springDisplacement * springConstant); // multiply direction by magnitude
    body->addForceAtWorldPoint(force, localConnectionPtWorld);
    ///printf("%f, %f, %f\n", force.x, force.y, force.z);
    //printf("%f, %f, %f\n\n\n", body->position.x, body->position.y, body->position.z);
}