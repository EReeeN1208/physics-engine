cmake_minimum_required(VERSION 3.20)
project(physics-engine-demo)

set(CMAKE_CXX_STANDARD 23)
set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -static-libstdc++ -static-libgcc")
set(CMAKE_FIND_LIBRARY_SUFFIXES ".a")
set(BUILD_SHARED_LIBS OFF)
set(CMAKE_EXE_LINKER_FLAGS "-static")

include(FetchContent)

# Generate compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


# Dependencies
#set(RAYLIB_VERSION 5.5)
#
#FetchContent_Declare(
#        raylib
#        DOWNLOAD_EXTRACT_TIMESTAMP OFF
#        URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
#        FIND_PACKAGE_ARGS
#)
#
#FetchContent_MakeAvailable(raylib)

add_subdirectory(vendor/raylib-master)
add_subdirectory(vendor/physics-engine)

add_executable(${PROJECT_NAME} MACOSX_BUNDLE
        src/scenario1.cpp
        src/scenario2.cpp
        src/scenarios.h
        src/scenario_util.cpp
        src/scenario_util.h
        src/scenario3.cpp)

add_subdirectory(src)

target_link_libraries(${PROJECT_NAME} raylib)
target_link_libraries(${PROJECT_NAME} physics-engine)

set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_GUI_IDENTIFIER com.erenkural.physics_engine_demo
        MACOSX_BUNDLE_BUNDLE_NAME "Physics Engine Demo"
)

# Checks if OSX and links appropriate frameworks (Only required on MacOS)
if (APPLE)
    target_link_libraries(${PROJECT_NAME} "-framework IOKit")
    target_link_libraries(${PROJECT_NAME} "-framework Cocoa")
    target_link_libraries(${PROJECT_NAME} "-framework OpenGL")
endif()

if(APPLE)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>/Contents/Resources/assets"
    )
else()
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
    )
endif()


if(APPLE)
    set(CODESIGN_ID "Developer ID Application: Eren Kural (HMYF6GN4F7)")
    add_custom_command(
            TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND codesign --force --timestamp --options runtime
            --sign "${CODESIGN_ID}"
            "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>/Contents/MacOS/${PROJECT_NAME}"
            COMMAND codesign --force --timestamp --options runtime
            --sign "${CODESIGN_ID}"
            "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>"
            COMMENT "Signing bundle components"
            VERBATIM
    )
endif()
