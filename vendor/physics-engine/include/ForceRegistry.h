//
// Created by erenk on 2/9/2026.
//

#ifndef FORCEREGISTRY_H
#define FORCEREGISTRY_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "ForceGenerator.h"
#include "RigidBody.h"

using namespace glm;
namespace physics_engine {
    class ForceRegistry {
    protected:
        struct ForceRegistration {
            RigidBody *body;
            ForceGenerator *gen;
        };

        typedef std::vector<ForceRegistration> Registry;

        Registry registrations;
    public:
        void add(RigidBody *body, ForceGenerator *gen);
        void clear();

        void updateForces(float dt);
    };
}



#endif //FORCEREGISTRY_H
