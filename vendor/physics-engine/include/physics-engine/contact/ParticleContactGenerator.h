//
// Created by erenk on 1/20/2026.
//

#ifndef PARTICLECONTACTGENERATOR_H
#define PARTICLECONTACTGENERATOR_H
#include "ParticleContact.h"

namespace physics_engine {

class ParticleContactGenerator {
public:

    virtual unsigned fillContact(ParticleContact *contact, unsigned int limit) const = 0;
};

} // physics_engine

#endif //PARTICLECONTACTGENERATOR_H
