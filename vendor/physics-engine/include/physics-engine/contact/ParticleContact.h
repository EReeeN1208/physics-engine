//
// Created by erenk on 1/19/2026.
//

#ifndef PARTICLECONTACT_H
#define PARTICLECONTACT_H
#include <physics-engine/particle.h>

namespace physics_engine {
    class ParticleContact {
    public:
        // Holds particles involved in the contact
        // Second particle can be null for contacts with scenery
        Particle* p1;
        Particle* p2;

        // Coefficient of restitution
        // 1-> no energy lost, elastic collision
        // 0-> all energy lost, totally inelastic collision
        real restitution;

        // Direction of contact from first objects perspective
        Vector3 contactNormal;

        real penetration;

        ParticleContact();

        ParticleContact(Particle* p1, Particle* p2, real restitution, Vector3 contactNormal);

        void resolve(real dt);

        real calculateSeparatingVelocity() const;

    private:
        void resolveVelocity(real dt);

        void resolvePenetration(real dt);
    };


}

#endif //PARTICLECONTACT_H
