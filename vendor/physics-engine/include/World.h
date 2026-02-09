//
// Created by erenk on 2/7/2026.
//



#ifndef WORLD_H
#define WORLD_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "ForceRegistry.h"
#include "RigidBody.h"


using namespace glm;

namespace physics_engine {
    class World {

        typedef std::vector<RigidBody*> BodyRegistry;

    public:
        BodyRegistry bodyRegistrations;

        ForceRegistry forceRegistry;

        World();

        void startFrame();

        void runPhysics(float dt);

    };

}



#endif //WORLD_H
