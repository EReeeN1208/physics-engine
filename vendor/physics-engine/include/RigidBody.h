//
// Created by erenk on 2/2/2026.
//

#ifndef BODY_H
#define BODY_H


#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

using namespace glm;

#define F_UNSPECIFIED 'u'
#define F_NET 'n'
#define F_TYPE_GRAVITY 'g'
#define F_TYPE_SPRING 's'

namespace physics_engine {
    class RigidBody {
    private:
        float inverseMass;
        float mass;

        mat3 inverseInertiaTensor;
        mat3 inertiaTensor;

    public:

        struct ForceComponent {
            char forceType;
            vec3 forceComponent;
            vec3 forceWorldPoint;
        };

        typedef std::vector<ForceComponent> ForceComponents;

        RigidBody(vec3 pos, vec3 vel, float mass, bool earthGravity);
        RigidBody(vec3 pos, float mass, bool earthGravity);


        vec3 position;
        quat orientation;


        vec3 velocity;
        vec3 angularVelocity;

        vec3 acceleration;

        // derived types that are not modified in code

        // translated than rotated;
        mat4 transformMatrix;
        // (tensor transformed to world coordinates)
        mat4 inverseInertiaTensorWorld;

        vec3 netForceAccumulator;
        vec3 netTorqueAccumulator;

        ForceComponents forceComponents;
        ForceComponent netForce;
        vec3 netAcceleration;

        // Rough approximation of drag that removes a small portion of the object's velocity at each update.
        // Damping is required to remove energy added through numerical instability in the integrator.
        // Value of 1 -> No damping, 0 Friction
        // Value of 0 -> Velocity always reduced to 0. Object does not maintain velocity without a force acting upon it. High friction.
        float linearDamping;
        float angularDamping;

        // Inverse of the mass of the particle.
        // Storing the inverse proves more useful than storing the actual mass, since a = f/m
        // Do not manually alter

        vec3 getPointInWorldSpace(const vec3& pObject);

        void calculateDerivedData();

        void integrate(float dt);

        void addForce(const vec3& f);

        void addForceAtWorldPoint(const vec3& f, const vec3& pWorld);
        void addForceAtBodyPoint(const vec3& f, const vec3& pObject);

        void clearNetForceAccumulation();
        void clearNetTorqueAccumulation();

        void setMass(float m);
        float getMass() const;

        void setInverseMass(float invMass);
        float getInverseMass() const;

        void setInertiaTensor(mat3 i);
        mat3 getInertiaTensor() const;

        void setInverseInertiaTensor(mat3 i);
        mat3 getInverseInertiaTensor() const;

        //vec3 getAcceleration();
        //vec3 getVelocity();
        //vec3 getPosition();

        //void setAcceleration(vec3 vec);
        //void setVelocity(vec3 vec);
        //void setPosition(vec3 vec);
    };
};



#endif //BODY_H
