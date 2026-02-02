//
// Created by erenk on 2/2/2026.
//

#include "ForceGenerator.h"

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
