cmake_minimum_required(VERSION 3.30)
project(PHYSICS-ENGINE)
set(CMAKE_CXX_STANDARD 17)

add_library(${PROJECT_NAME} physics_engine.cpp include/constants.h
        src/RigidBody.cpp
        include/RigidBody.h
        src/ForceGenerator.cpp
        include/ForceGenerator.h
        src/World.cpp
        include/World.h
        src/ForceRegistry.cpp
        include/ForceRegistry.h
)

add_subdirectory(vendor/glm-1.0.2)
target_link_libraries(PHYSICS-ENGINE glm::glm-header-only)

add_library(physics-engine ALIAS ${PROJECT_NAME})

target_include_directories( ${PROJECT_NAME}
        PUBLIC ${PROJECT_SOURCE_DIR}/include
)