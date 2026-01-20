project(PHYSICS-ENGINE)

add_library(${PROJECT_NAME} physics_engine.cpp src/Particle.cpp src/force/ParticleForceGenerator.cpp src/force/ParticleForceRegistry.cpp
        include/physics-engine/contact/ParticleContact.h
        src/contact/ParticleContact.cpp
        src/contact/ParticleContactResolver.cpp
        include/physics-engine/contact/ParticleContactResolver.h
        src/contact/ParticleLink.cpp
        include/physics-engine/contact/ParticleLink.h
        src/ParticleWorld.cpp
        include/physics-engine/ParticleWorld.h
        src/contact/ParticleContactGenerator.cpp
        include/physics-engine/contact/ParticleContactGenerator.h)
add_library(physics-engine ALIAS ${PROJECT_NAME})

target_include_directories( ${PROJECT_NAME}
        PUBLIC ${PROJECT_SOURCE_DIR}/include
)