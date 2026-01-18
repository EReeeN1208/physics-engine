//
// Created by erenk on 1/18/2026.
//

#include <physics-engine/force/ParticleForceGenerator.h>

using namespace physics_engine;

ParticleGravity::ParticleGravity(Vector3& gravity) {
    this->gravity = gravity;
}

void ParticleGravity::updateForce(Particle *particle, real dt) {
    if (particle->getInverseMass() == 0) return;

    particle->addForce(gravity * particle->getMass());
}

ParticleDrag::ParticleDrag(real k1, real k2) {
    this->k1 = k1;
    this->k2 = k2;
}

void ParticleDrag::updateForce(Particle *particle, real dt) {
    Vector3 particleVelocity = particle->velocity;
    if (particleVelocity.isZero()) return;

    real magnitude = particleVelocity.magnitude();
    // Essentially Fd = -(av + bv^2), a formula combining both drag models that come up in physics C
    Vector3 force = (particleVelocity * k1 + particleVelocity * magnitude * k2) * -1.0;
    particle->addForce(force);

}

ParticleSpring::ParticleSpring(Particle *other, real k, real restLength) {
    this->other = other;
    this->k = k;
    this->restLength = restLength;
}

void ParticleSpring::updateForce(Particle *particle, real dt) {
    // distance = distance vector3 starting from start of spring to end of spring
    Vector3 distance = particle->position - other->position;
    real forceMagnitude = -(k * real_abs(distance.magnitude() - restLength));
    Vector3 force = distance.getNormalVector() * forceMagnitude;
    particle->addForce(force);
}

ParticleAnchoredSpring::ParticleAnchoredSpring(Vector3 *anchor, real k, real restLength) {
    this->anchor = anchor;
    this->k = k;
    this->restLength = restLength;
}

void ParticleAnchoredSpring::updateForce(Particle *particle, real dt) {
    // distance = distance vector3 starting from start of spring to end of spring
    Vector3 distance = particle->position - *anchor;
    real forceMagnitude = -(k * real_abs(distance.magnitude() - restLength));
    Vector3 force = distance.getNormalVector() * forceMagnitude;
    particle->addForce(force);
}

ParticleBungee::ParticleBungee(Particle *other, real k, real restLength) {
    this->other = other;
    this->k = k;
    this->restLength = restLength;
}

void ParticleBungee::updateForce(Particle *particle, real dt) {
    // distance = distance vector3 starting from start of spring to end of spring
    Vector3 distance = particle->position - other->position;
    real distanceLength = distance.magnitude();
    if (distanceLength < restLength) return;

    real forceMagnitude = -(k * (distanceLength - restLength));
    Vector3 force = distance.getNormalVector() * forceMagnitude;
    particle->addForce(force);
}

ParticleBuoyancy::ParticleBuoyancy(real maxDepth, real volume, real waterHeight, real liquidDensity) {
    this->maxDepth = maxDepth;
    this->volume = volume;
    this->waterHeight = waterHeight;
    this->liquidDensity = liquidDensity;
}

ParticleBuoyancy::ParticleBuoyancy(real maxDepth, real volume, real waterHeight) {
    this->maxDepth = maxDepth;
    this->volume = volume;
    this->waterHeight = waterHeight;
    this->liquidDensity = 1000;
}

void ParticleBuoyancy::updateForce(Particle *particle, real dt) {

    real depth = particle->position.y;

    // not submerged
    if (depth >= waterHeight + maxDepth) {
        // fully submerged
        return;
    }
    Vector3 force = Vector3(0,0,0);

    // fully submerged
    if (waterHeight - maxDepth >= depth) {
        force.y = volume * liquidDensity;

    }
    // partially submerged
    else {
        real submergePercent = (depth - maxDepth - waterHeight) / (2.0 * maxDepth);
        force.y = volume * liquidDensity * -submergePercent;

    }
    force.debugPrint();
    particle->addForce(force);

}