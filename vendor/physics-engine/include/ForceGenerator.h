//
// Created by erenk on 2/2/2026.
//

#ifndef FORCEGENERATOR_H
#define FORCEGENERATOR_H
#include "RigidBody.h"



using namespace glm;
namespace physics_engine {
    class ForceGenerator {
    public:
        // overload to apply force according to force source
        virtual void updateForce(RigidBody *body, float dt) = 0;
    };

    class GravityForce : public ForceGenerator {
        vec3 gravity;
    public:
        GravityForce(const vec3 &gravity);

        virtual void updateForce(RigidBody *body, float dt);
    };

    class DragForce : public ForceGenerator {
        float k1;
        float k2;
    public:
        DragForce(float k1, float k2);

        virtual void updateForce(RigidBody *body, float dt);
    };

    class SpringForce : public ForceGenerator {
        // Connection point in the objects local coordinates
        vec3 localConnectionPoint;

        // Connection point in the other objects local coordinates
        vec3 otherConnectionPoint;

        RigidBody *other;
    public:

        float springConstant;
        float restLength;

        SpringForce(const vec3 &localConnectionPoint, const vec3 &otherConnectionPoint,
            RigidBody *other, float springConstant, float restLength);

        virtual void updateForce(RigidBody *body, float dt);
    };

    class AnchoredSpringForce : public ForceGenerator {
        // Connection point in the objects local coordinates
        vec3 localConnectionPoint;

        // Connection point in world coordinates
        vec3 anchorPoint;
    public:

        float springConstant;
        float restLength;

        AnchoredSpringForce(const vec3 &localConnectionPoint, const vec3 &anchorPoint, float springConstant, float restLength);

        virtual void updateForce(RigidBody *body, float dt);
    };
}



#endif //FORCEGENERATOR_H
