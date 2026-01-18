//
// Created by erenk on 1/18/2026.
//
#pragma once

#ifndef PARTICLEFORCEREGISTRY_H
#define PARTICLEFORCEREGISTRY_H
#include <vector>

#include "ParticleForceGenerator.h"
#include "physics-engine/Particle.h"
#include "physics-engine/precision.h"


namespace physics_engine {

    // Holds every force and each particle that they apply to
    class ParticleForceRegistry {
    protected:
        struct ParticleForceRegistration {
            Particle *particle = nullptr;
            ParticleForceGenerator *fg = nullptr;
        };

        typedef std::vector<ParticleForceRegistration> Registry;

        Registry registrations;
    public:

        // add a force affecting a particle to the registry
        void add(Particle* particle, ParticleForceGenerator *fg);

        // clears all records of the registry
        void clear();

        //call force generators to update forces of their corresponding particles
        void updateForces(real dt);
    };
}



#endif //PARTICLEFORCEREGISTRY_H
