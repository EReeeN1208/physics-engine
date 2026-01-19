//
// Created by erenk on 1/19/2026.
//

#include <physics-engine/contact/ParticleContact.h>

#include <physics-engine/constants.h>
using namespace physics_engine;

ParticleContact::ParticleContact(Particle *p1, Particle *p2, real restitution, Vector3 contactNormal) {
    this->p1 = p1;
    this->p2 = p2;
    this->restitution = restitution;
    this->contactNormal = contactNormal;
}

void ParticleContact::resolve(real dt) {
    resolveVelocity(dt);
    resolvePenetration(dt);
}

real ParticleContact::calculateSeparatingVelocity() const {
    Vector3 relativeVelocity = p1->velocity;
    if (p2 != nullptr) {
        relativeVelocity -= p2->velocity;
    }
    return relativeVelocity * contactNormal;
}

void ParticleContact::resolveVelocity(real dt) {

    real separatingVelocity = calculateSeparatingVelocity();

    if (separatingVelocity>0) {
        // no need to resolve
        return;
    }
    real newSeparatingVelocity = -separatingVelocity * restitution;


    Vector3 accCausedVelocity = p1->acceleration;
    if (p2 != nullptr) {
        accCausedVelocity -= p2->acceleration;
    }
    real accCausedSepVelocity = accCausedVelocity * contactNormal * dt;

    if (accCausedSepVelocity < 0) {
        newSeparatingVelocity += restitution * accCausedSepVelocity;

        if (newSeparatingVelocity < 0) newSeparatingVelocity = 0;
    }


    real deltaVelocity = newSeparatingVelocity - separatingVelocity;

    real inverseMassTotal = p1->getInverseMass();
    if (p2 != nullptr) {
        inverseMassTotal += p2->getInverseMass();
    }

    if (inverseMassTotal <= 0) {
        // no velocity change if both particles have infinite mass
        return;
    }

    real impulse = deltaVelocity * inverseMassTotal;

    Vector3 impulsePerInverseMass = contactNormal * impulse;
    p1->velocity += impulsePerInverseMass * p1->getMass();
    if (p2 != nullptr) {
        // direction is reversed
        p2->velocity -= impulsePerInverseMass * p2->getMass();
    }
}

void ParticleContact::resolvePenetration(real dt) {
    if (penetration<=0) {
        // no need to resolve
        return;
    }

    real inverseMassTotal = p1->getInverseMass();
    if (p2 != nullptr) {
        inverseMassTotal += p2->getInverseMass();
    }

    if (inverseMassTotal <= 0) {
        // no velocity change if both particles have infinite mass
        return;
    }

    Vector3 movePerInverseMass = contactNormal * (-penetration/inverseMassTotal);

    p1->position += movePerInverseMass * p1->getInverseMass();
    if (p2 != nullptr) {
        // direction is reversed
        p2->position -= movePerInverseMass * p2->getInverseMass();
    }

}
