//
// Created by erenk on 2/7/2026.
//

#include "World.h"

#include <cstdio>

using namespace physics_engine;

World::World() {

}

void World::startFrame() {
    for (RigidBody* body : bodyRegistrations) {
        body->clearNetForceAccumulation();
        body->clearNetTorqueAccumulation();
        body->calculateDerivedData();
    }
}

void World::runPhysics(float dt) {
    forceRegistry.updateForces(dt);

    for (RigidBody* body : bodyRegistrations) {
        body->integrate(dt);
        //printf("bla\n");
    }
}
