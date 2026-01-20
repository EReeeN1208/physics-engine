//
// Created by erenk on 1/17/2026.
//

#ifndef PARTICLE_H
#define PARTICLE_H
#include "constants.h"
#include "core.h"

namespace physics_engine {
    class Particle {
    private:
        real inverseMass;
        real mass;
    protected:
        Vector3 acceleration;
    public:
        Particle(Vector3 pos, Vector3 vel, real mass, bool earthGravity);
        Particle(Vector3 pos, real mass, bool earthGravity);

        //Altered by the integrator. Do not manually alter
        Vector3 position;
        //Altered by the integrator. Do not manually alter
        Vector3 velocity;
        Vector3 netForceAccumulator;

        // Rough approximation of drag that removes a small portion of the object's velocity at each update.
        // Damping is required to remove energy added through numerical instability in the integrator.
        // Value of 1 -> No damping, 0 Friction
        // Value of 0 -> Velocity always reduced to 0. Object does not maintain velocity without a force acting upon it. High friction.
        real damping;

        // Inverse of the mass of the particle.
        // Storing the inverse proves more useful than storing the actual mass, since a = f/m
        // Do not manually alter


        void integrate(real dt);

        void addForce(const Vector3& f);

        void clearNetForceAccumulation();

        void setMass(real m);

        real getMass() const;

        void setInverseMass(real invMass);

        real getInverseMass() const;

        Vector3 getAcceleration();
        Vector3 getVelocity();
        Vector3 getPosition();

        void setAcceleration(Vector3 vec);
        void setVelocity(Vector3 vec);
        void setPosition(Vector3 vec);
    };


}

#endif //PARTICLE_H
