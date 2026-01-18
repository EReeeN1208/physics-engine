project(PHYSICS-ENGINE)

add_library(${PROJECT_NAME} physics_engine.cpp src/Particle.cpp src/force/ParticleForceGenerator.cpp src/force/ParticleForceRegistry.cpp)
add_library(physics-engine ALIAS ${PROJECT_NAME})

target_include_directories( ${PROJECT_NAME}
        PUBLIC ${PROJECT_SOURCE_DIR}/include
)