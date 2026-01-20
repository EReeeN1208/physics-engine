//
// Created by erenk on 1/19/2026.
//

#ifndef PARTICLELINK_H
#define PARTICLELINK_H
#include "ParticleContact.h"
#include "ParticleContactGenerator.h"


namespace physics_engine {
    class ParticleLink : public ParticleContactGenerator {
    public:
        // the two particles connected by this link
        Particle* p1;
        Particle* p2;

        real currentLength() const;

        // Fills the given contact structure with the contact information needed to
        // Prevent the link from having its constraints violated.
        // > The contact pointer should point to the first available contact in a contact array
        // > The limit is the maximum number of contacts in the array that can be written to.
        // > The function returns the number of contacts that have been written to
        // > When there is only a single contact, the pointer can be to a single element
        // > In such case, it is assumed that limit >= 1 and that the function returns either 1 or 0
        virtual unsigned int fillContact(ParticleContact *contact, unsigned int limit) const = 0;
    };

    class ParticleCable : public ParticleLink {
    public:
        real maxLength;

        real restitution;

        ParticleCable(Particle* p1, Particle* p2, real maxLength, real restitution);

        virtual unsigned int fillContact(ParticleContact *contact, unsigned int limit) const;
    };

    class ParticleRod : public ParticleLink {
    public:
        real length;

        ParticleRod(Particle* p1, Particle* p2, real length);

        virtual unsigned int fillContact(ParticleContact *contact, unsigned int limit) const;
    };
}



#endif //PARTICLELINK_H
