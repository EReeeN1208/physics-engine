//
// Created by erenk on 1/20/2026.
//

#include <physics-engine/ParticleWorld.h>

namespace physics_engine {
    ParticleWorld::ParticleWorld(unsigned int maxContacts, unsigned int maxIterations):
        contactResolver(maxIterations), forceRegistry()
    {
        this->maxContacts = maxContacts;
        this->maxIterations = maxIterations;

        this->contacts = new ParticleContact[maxContacts];

    }

    void ParticleWorld::startFrame() {
        for (auto & particle : particles) {
            particle->clearNetForceAccumulation();
        }
    }

    unsigned int ParticleWorld::generateContacts() {
        unsigned limit = maxContacts;

        ParticleContact *nextContact = contacts;


        // iterate through contact generators, using limit as contact capacity remaining
        for (const auto & contactGenerator : contactGenerators) {
            unsigned used = contactGenerator->fillContact(nextContact, limit);
            limit -= used;
            nextContact+= used;
            if (limit <= 0) break;
        }

        return maxContacts - limit;
    }

    void ParticleWorld::integrate(real dt) {
        for (auto & particle : particles) {
            particle->integrate(dt);
        }
    }

    void ParticleWorld::runPhysics(real dt) {
        // update all forces
        forceRegistry.updateForces(dt);

        // integrate each particle
        integrate(dt);

        // generate contacts
        unsigned int usedContacts = generateContacts();

        if (maxIterations == 0) {
            contactResolver.setMaxIterations(usedContacts * 3);
        }

        // resolve contacts
        contactResolver.resolveContacts(contacts, usedContacts, dt);

    }
} // physics_engine