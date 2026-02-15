//
// Created by erenk on 2/9/2026.
//

#include "ForceRegistry.h"

#include <cstdio>

using namespace physics_engine;

void ForceRegistry::add(RigidBody *body, ForceGenerator *gen) {
    registrations.push_back({body, gen});
}

void ForceRegistry::clear() {
    registrations.clear();
}

void ForceRegistry::updateForces(float dt) {
    for (const ForceRegistration& reg : registrations) {
        reg.gen->updateForce(reg.body, dt);
        //printf("blabla\n");
    }
}
