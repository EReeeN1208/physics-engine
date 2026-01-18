//
// Created by erenk on 1/18/2026.
//
#include <physics-engine/force/ParticleForceRegistry.h>
#include <physics-engine/force/ParticleForceGenerator.h>

using namespace physics_engine;

void ParticleForceRegistry::add(Particle* particle, ParticleForceGenerator *fg) {
    ParticleForceRegistration pfg;
    pfg.particle = particle;
    pfg.fg = fg;
    registrations.push_back(pfg);
}

void ParticleForceRegistry::clear() {
    registrations.clear();
}

void ParticleForceRegistry::updateForces(real dt) {
    Registry::iterator i = registrations.begin();

    for (; i!= registrations.end(); i++) {
        i->fg->updateForce(i->particle, dt);
    }
}