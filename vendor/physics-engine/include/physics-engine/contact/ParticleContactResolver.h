//
// Created by erenk on 1/19/2026.
//

#ifndef PARTICLECONTACTRESOLVER_H
#define PARTICLECONTACTRESOLVER_H
#include "ParticleContact.h"


namespace physics_engine {
    class ParticleContactResolver {

    protected:
        // Max and Utilised iterations
        unsigned int maxIterations;
        unsigned int iterationsUsed;

    public:
        ParticleContactResolver(unsigned int maxIterations);

        void setMaxIterations(unsigned int maxIterations);

        void resolveContacts(ParticleContact *contactArray, unsigned int numContacts, real dt);
    };
}



#endif //PARTICLECONTACTRESOLVER_H
