//
// Created by erenk on 2/2/2026.
//

#include "RigidBody.h"

#include "constants.h"

#define GLM_ENABLE_EXPERIMENTAL

#include <iostream>

#include "glm/gtx/quaternion.hpp"

using namespace physics_engine;
using namespace glm;

void PrintMat4(const glm::mat4& m)
{
    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 4; ++col)
        {
            std::cout << m[col][row] << " ";
        }
        std::cout << "\n";
    }
}

RigidBody::RigidBody(vec3 pos, vec3 vel, float mass, bool earthGravity) {
    this->position = pos;
    this->velocity = vel;
    this->orientation = glm::quat();
    this->angularVelocity = vec3 {0.0, 0.0, 0.0};
    setMass(mass);
    this->acceleration = vec3 {0, earthGravity ? -GRAVITATIONAL_CONSTANT : 0, 0};
    this->linearDamping = 1.0f;
    this->angularDamping = 1.0f;
    this->netForceAccumulator = vec3 {0.0, 0.0, 0.0};
    this->netTorqueAccumulator = vec3 {0.0, 0.0, 0.0};
}

RigidBody::RigidBody(vec3 pos, float mass, bool earthGravity) {
    this->position = pos;
    this->velocity = vec3 {0.0, 0.0, 0.0};
    this->orientation = glm::quat();
    this->angularVelocity = vec3 {0.0, 0.0, 0.0};
    setMass(mass);
    this->acceleration = vec3 {0, earthGravity ? -GRAVITATIONAL_CONSTANT : 0, 0};
    this->linearDamping = 1.0f;
    this->angularDamping = 1.0f;
    this->netForceAccumulator = vec3 {0.0, 0.0, 0.0};
    this->netTorqueAccumulator = vec3 {0.0, 0.0, 0.0};
}

vec3 RigidBody::getPointInWorldSpace(const vec3 &pObject) {
    return transformMatrix * vec4(pObject, 1.0f);
}

void RigidBody::calculateDerivedData() {
    mat3 _rot = toMat3(orientation);
    printf("%f, %f, %f, %f\n", orientation.x, orientation.y, orientation.z, orientation.w);
    transformMatrix = translate(mat4(1.0f), position) * mat4(_rot);
    inverseInertiaTensorWorld = _rot * inverseInertiaTensor * transpose(_rot);

    PrintMat4(transformMatrix);
}

void RigidBody::integrate(float dt)  {

    assert(dt >= 0.0);

    vec3 netAcceleration = acceleration;
    printf("netacc %f, %f, %f\n", netAcceleration.x, netAcceleration.y, netAcceleration.z);
    netAcceleration += (inverseMass * netForceAccumulator);
    printf("netacc %f, %f, %f\n", netAcceleration.x, netAcceleration.y, netAcceleration.z);

    vec3 netAngularAcceleration = mat3(inverseInertiaTensorWorld) * netTorqueAccumulator;

    printf("netAngularAcceleration %f, %f, %f\n", netAngularAcceleration.x, netAngularAcceleration.y, netAngularAcceleration.z);

    // Update velocity
    velocity+=netAcceleration*dt;

    angularVelocity+=netAngularAcceleration*dt;

    // Impose drag
    //velocity*=powf(linearDamping, dt);         //prefer with slow frame rates &/or large damping values
    //angularVelocity*=powf(angularDamping, dt); //prefer with slow frame rates &/or large damping values

    velocity *= linearDamping;        //prefer for damping values closer to 1
    angularVelocity *= angularDamping; //prefer for damping values closer to 1

    // Update position and orientation
    position += velocity*dt;
    position += netAcceleration*(0.5f * dt * dt);
    /*
    quat omega = quat(0.0f, angularVelocity.x, angularVelocity.y, angularVelocity.z);

    quat dq = 0.5f * omega * dt;
    orientation = glm::normalize(orientation + dq*dt);

    */
    printf("angular velocity %f, %f, %f\n", angularVelocity.x, angularVelocity.y, angularVelocity.z);


    float angle = glm::length(angularVelocity) * dt;
    if (angle > 1e-6f) {
        glm::vec3 axis = glm::normalize(angularVelocity);
        glm::quat delta = glm::angleAxis(angle, axis);
        orientation = glm::normalize(delta * orientation);
    }

    printf("quat: %f, %f, %f, %f\n", orientation.x, orientation.y, orientation.z, orientation.w);

    calculateDerivedData();

    // Clear net force accumulation
    clearNetForceAccumulation();
    clearNetTorqueAccumulation();
}

void RigidBody::addForce(const vec3 &f) {
    netForceAccumulator += f;
}

void RigidBody::addForceAtWorldPoint(const vec3 &f, const vec3 &pWorld) {

    vec3 pt = pWorld - position;

    addForce(f);

    printf("cross world %f %f %f\n", cross(pWorld, f).x, cross(pWorld, f).y, cross(pWorld, f).z);

    netTorqueAccumulator += cross(pt, f);
}

//f -> direction is in world coordinates
//p -> force application point is expected in object coordinates
void RigidBody::addForceAtBodyPoint(const vec3& f, const vec3& pObject) {
    vec3 pWorld = getPointInWorldSpace(pObject);
    addForceAtWorldPoint(f, pWorld);
}

void RigidBody::clearNetForceAccumulation() {
    netForceAccumulator = vec3(0.0f);
}

void RigidBody::clearNetTorqueAccumulation() {
    netTorqueAccumulator = vec3(0.0f);
}

void RigidBody::setMass(float m) {
    inverseMass = 1/m;
    mass = m;
}

float RigidBody::getMass() const {
    return mass;
}

void RigidBody::setInverseMass(float invMass) {
    inverseMass = invMass;
    mass = 1/invMass;
}

float RigidBody::getInverseMass() const {
    return inverseMass;
}

void RigidBody::setInertiaTensor(mat3 i) {
    inertiaTensor = i;
    inverseInertiaTensor = inverse(i);
}

mat3 RigidBody::getInertiaTensor() const {
    return inertiaTensor;
}

void RigidBody::setInverseInertiaTensor(mat3 i) {
    inertiaTensor = inverse(i);
    inverseInertiaTensor = i;
}

mat3 RigidBody::getInverseInertiaTensor() const {
    return inverseInertiaTensor;
}

/*
vec3 RigidBody::getAcceleration() {
    return acceleration;
}

vec3 RigidBody::getVelocity() {
    return velocity;
}

vec3 RigidBody::getPosition() {
    return position;
}

void RigidBody::setAcceleration(vec3 vec) {
    acceleration = vec;
}
void RigidBody::setVelocity(vec3 vec) {
    velocity = vec;
}
void RigidBody::setPosition(vec3 vec) {
    position = vec;
}
*/
