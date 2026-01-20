//
// Created by erenk on 1/19/2026.
//

#include <physics-engine/contact/ParticleContactResolver.h>

physics_engine::ParticleContactResolver::ParticleContactResolver(unsigned int maxIterations) {
    this->maxIterations = maxIterations;
}

void physics_engine::ParticleContactResolver::setMaxIterations(unsigned int maxIterations) {
    this->maxIterations = maxIterations;
}

void physics_engine::ParticleContactResolver::resolveContacts(ParticleContact *contactArray, unsigned int numContacts, real dt) {
    //maxIterations = numContacts * 3;
    iterationsUsed = 0;

    while (iterationsUsed < maxIterations) {
        real maxClosingVelocity = 0;
        unsigned int maxIndex = numContacts;
        for (unsigned int i = 0; i < numContacts; i++) {
            real sepVel = contactArray[i].calculateSeparatingVelocity();
            if (sepVel < maxClosingVelocity) {
                maxClosingVelocity = sepVel;
                maxIndex = i;
            }
        }

        if (maxIndex == numContacts) break;

        contactArray[maxIndex].resolve(dt);

        iterationsUsed++;
    }
}
