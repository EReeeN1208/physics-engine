//
// Created by erenk on 1/20/2026.
//

#ifndef PARTICLEWORLD_H
#define PARTICLEWORLD_H
#include "Particle.h"
#include "contact/ParticleContactGenerator.h"
#include "contact/ParticleContactResolver.h"
#include "force/ParticleForceRegistry.h"

namespace physics_engine {

class ParticleWorld {

private:
    /*
    struct ParticleRegistration {
        Particle *particle;
        ParticleRegistration *next;
    };

    struct ContactGeneratorRegistration {
        ParticleContactGenerator *gen;
        ContactGeneratorRegistration *next;
    };

    ParticleRegistration* firstParticle;
    ContactGeneratorRegistration* firstContactGenerator;
    */
    typedef std::vector<Particle*> ParticlesList;
    typedef std::vector<ParticleContactGenerator*> ContactGeneratorsList;

    // Contacts array
    ParticleContact *contacts;
    // Max number of contacts (size of contacts array)
    unsigned int maxContacts;

    // Set to 0 to use 3 * contacts
    unsigned int maxIterations;

    public:
    ParticlesList particles;
    ContactGeneratorsList contactGenerators;

    ParticleForceRegistry forceRegistry;
    ParticleContactResolver contactResolver;

    // maxContacts should be high
    // maxIterations should be high or 0
    ParticleWorld(unsigned int maxContacts, unsigned int maxIterations);

    void startFrame();

    // calls each of the registered contact generators to report their contacts. Returns the number of contacts generated
    unsigned int generateContacts();

    // integrate particles in this world
    void integrate(real dt);

    // process all the physics
    void runPhysics(real dt);
};

} // physics_engine

#endif //PARTICLEWORLD_H
