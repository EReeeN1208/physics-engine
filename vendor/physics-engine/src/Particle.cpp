//
// Created by erenk on 1/17/2026.
//

#include <cassert>
#include <physics-engine/Particle.h>

using namespace physics_engine;

Particle::Particle(Vector3 pos, Vector3 vel, real mass, bool earthGravity) {
    this->position = pos;
    this->velocity = vel;
    setMass(mass);
    this->acceleration = Vector3 {0, earthGravity ? -GRAVITATIONAL_CONSTANT : 0, 0};
    this->damping = 1.0;
    this->netForceAccumulator = Vector3 {0.0, 0.0, 0.0};
}

Particle::Particle(Vector3 pos, real mass, bool earthGravity) {
    this->position = pos;
    this->velocity = Vector3 {0.0, 0.0, 0.0};
    setMass(mass);
    this->acceleration = Vector3 {0, earthGravity ? -GRAVITATIONAL_CONSTANT : 0, 0};
    this->damping = 1.0;
    this->netForceAccumulator = Vector3 {0.0, 0.0, 0.0};
}

void Particle::integrate(real dt)  {

    assert(dt >= 0.0);

    // Update position
    position.addScaledVector(velocity, dt);
    position.addScaledVector(acceleration, 0.5 * dt * dt);

    Vector3 netAcceleration = acceleration;
    netAcceleration.addScaledVector(netForceAccumulator, inverseMass);

    // Update velocity
    velocity.addScaledVector(netAcceleration, dt);

    // Impose drag
    velocity*=real_pow(damping, dt); //prefer with slow frame rates &/or large damping values
    // velocity *= damping; //prefer for damping values closer to 1

    // Clear net force accumulation
    clearNetForceAccumulation();
}

void Particle::addForce(const Vector3 &f) {
    netForceAccumulator += f;
}

void Particle::clearNetForceAccumulation() {
    netForceAccumulator.clear();
}

void Particle::setMass(real m) {
    inverseMass = 1/m;
    mass = m;
}

real Particle::getMass() const {
    return mass;
}

void Particle::setInverseMass(real invMass) {
    inverseMass = invMass;
    mass = 1/invMass;
}

real Particle::getInverseMass() const {
    return inverseMass;
}

Vector3 Particle::getAcceleration() {
    return acceleration;
}

Vector3 Particle::getVelocity() {
    return velocity;
}

Vector3 Particle::getPosition() {
    return position;
}

void Particle::setAcceleration(Vector3 vec) {
    acceleration = vec;
}
void Particle::setVelocity(Vector3 vec) {
    velocity = vec;
}
void Particle::setPosition(Vector3 vec) {
    position = vec;
}