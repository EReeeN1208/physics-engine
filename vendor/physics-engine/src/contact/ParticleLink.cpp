//
// Created by erenk on 1/19/2026.
//

#include <physics-engine/contact/ParticleLink.h>

using namespace physics_engine;

real ParticleLink::currentLength() const {
    Vector3 relativePos = p1->position - p2->position;
    return relativePos.magnitude();
}

ParticleCable::ParticleCable(Particle *p1, Particle *p2, real maxLength, real restitution) {
    this->p1 = p1;
    this->p2 = p2;
    this->maxLength = maxLength;
    this->restitution = restitution;
}

unsigned int ParticleCable::fillContact(ParticleContact *contact, unsigned int limit) const {
    real length = currentLength();

    if (length < maxLength) {
        //no contact to resolve
        return 0;
    }

    contact->p1 = p1;
    contact->p2 = p2;

    //Calculate normal
    Vector3 normal = p2->position - p1->position;
    normal.normalize();

    contact->contactNormal = normal;

    contact->penetration = length-maxLength;
    contact->restitution = restitution;

}

ParticleRod::ParticleRod(Particle *p1, Particle *p2, real length) {
    this->p1 = p1;
    this->p2 = p2;
    this->length = length;
}

unsigned int ParticleRod::fillContact(ParticleContact *contact, unsigned int limit) const {
    real currentLen = currentLength();

    // Check wether constraint satisfied
    if (currentLen == length) {
        return 0;
    }

    contact->p1 = p1;
    contact->p1 = p2;

    Vector3 normal = p2->position - p1->position;
    normal.normalize();


    if (currentLength() > length) {
        // rod is stretched
        contact->contactNormal = normal;
        contact->penetration = currentLen - length;

    } else {
        // rod is compressed
        contact->contactNormal = -normal;
        contact->penetration = length - currentLength();
    }

    contact->restitution = 0;

    return 1;
}






