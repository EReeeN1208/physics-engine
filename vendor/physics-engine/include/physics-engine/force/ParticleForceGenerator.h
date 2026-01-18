//
// Created by erenk on 1/18/2026.
//


#ifndef PARTICLEFORCEGENERATOR_H
#define PARTICLEFORCEGENERATOR_H
#include "physics-engine/Particle.h"
#include "physics-engine/precision.h"


namespace physics_engine {

    class ParticleForceGenerator {
    public:
        virtual ~ParticleForceGenerator() = default;
        // overload to apply force according to force source
        virtual void updateForce(physics_engine::Particle *particle, real dt) = 0;
    };

        class ParticleGravity : public ParticleForceGenerator {
        Vector3 gravity;

    public:
        ParticleGravity(Vector3& grav);

        virtual void updateForce(Particle *particle, real dt);
    };

    class ParticleDrag : public ParticleForceGenerator {
        real k1;
        real k2;

    public:
        ParticleDrag(real k1, real k2);

        virtual void updateForce(Particle *particle, real dt);
    };

    class ParticleSpring : public ParticleForceGenerator {
        Particle* other;
        real k;
        real restLength;

    public:
        ParticleSpring(Particle* other, real k, real restLength);

        virtual void updateForce(Particle *particle, real dt);
    };

    class ParticleAnchoredSpring : public ParticleForceGenerator {
        Vector3* anchor;
        real k;
        real restLength;

    public:
        ParticleAnchoredSpring(Vector3* anchor, real k, real restLength);

        virtual void updateForce(Particle *particle, real dt);
    };

    class ParticleBungee : public ParticleForceGenerator {
        Particle* other;
        real k;
        real restLength;

    public:
        ParticleBungee(Particle* other, real k, real restLength);

        virtual void updateForce(Particle *particle, real dt);
    };

    class ParticleBuoyancy : public ParticleForceGenerator {
        // the maximum submersion depth of an object after which the applied buoyancy force will be the same
        // should be approximately equal to half the height of the object
        real maxDepth;

        // volume of the object
        real volume;

        // height of the liquid plane above y=0. Plane is assumed to be parallel to the xy plane
        real waterHeight;

        // unit: kg/m^3
        // pure water has a density of 1000kg/m^3 or 1kg/dm^3
        real liquidDensity;
    public:
        ParticleBuoyancy(real maxDepth, real volume, real waterHeight, real liquidDensity);

        // initialises buoyancy force with liquid density equal to that of water,
        ParticleBuoyancy(real maxDepth, real volume, real waterHeight);

        virtual void updateForce(Particle *particle, real dt);
    };
}



#endif //PARTICLEFORCEGENERATOR_H
