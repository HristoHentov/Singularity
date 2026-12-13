cmake_minimum_required(VERSION 3.20)

project(Singularity VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(SINGULARITY_USE_SYSTEM_DEPS "Use SDL2 and GLEW installed on the system when found" ON)

include(FetchContent)

# ---------------------------------------------------------------------------
# Dependencies: SDL2 (window, input, GL context) and GLEW (GL function loader).
# Uses installed packages when available, otherwise builds them from source.
# ---------------------------------------------------------------------------
find_package(OpenGL REQUIRED)

if(SINGULARITY_USE_SYSTEM_DEPS)
    find_package(SDL2 CONFIG QUIET)
    find_package(GLEW QUIET)
endif()

if(NOT TARGET SDL2::SDL2)
    message(STATUS "SDL2 not found on the system, fetching it")
    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    set(SDL_TEST OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(SDL2
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-2.30.10
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(SDL2)
endif()

if(NOT TARGET GLEW::GLEW)
    message(STATUS "GLEW not found on the system, fetching it")
    set(glew-cmake_BUILD_SHARED OFF CACHE BOOL "" FORCE)
    set(ONLY_LIBS ON CACHE BOOL "" FORCE)
    FetchContent_Declare(glew
        GIT_REPOSITORY https://github.com/Perlmint/glew-cmake.git
        GIT_TAG glew-cmake-2.2.0
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(glew)
    add_library(GLEW::GLEW ALIAS libglew_static)
endif()

# ---------------------------------------------------------------------------
# Application
# ---------------------------------------------------------------------------
set(APP_DIR ${CMAKE_CURRENT_SOURCE_DIR}/Singularity)

# Math library, shared by the app and the tests.
add_library(SingularityMath STATIC
    ${APP_DIR}/src/Maths/mat4.cpp
    ${APP_DIR}/src/Maths/vec2.cpp
    ${APP_DIR}/src/Maths/vec3.cpp
    ${APP_DIR}/src/Maths/vec4.cpp
)
target_include_directories(SingularityMath PUBLIC ${APP_DIR}/src)

add_executable(Singularity
    ${APP_DIR}/src/app/Main.cpp
    ${APP_DIR}/src/app/Singularity.cpp
    ${APP_DIR}/src/Camera.cpp
    ${APP_DIR}/src/Transform.cpp
    ${APP_DIR}/src/obj_loader.cpp
    ${APP_DIR}/src/Graphics/Mesh.cpp
    ${APP_DIR}/src/Graphics/Shader.cpp
    ${APP_DIR}/src/Graphics/Texture.cpp
    ${APP_DIR}/src/Graphics/Window.cpp
    ${APP_DIR}/src/Graphics/stb_image.cpp
    ${APP_DIR}/src/Input/Input.cpp
)

target_include_directories(Singularity PRIVATE ${APP_DIR}/src)
target_link_libraries(Singularity PRIVATE SingularityMath GLEW::GLEW OpenGL::GL)

# SDL2main provides the WinMain entry point on Windows.
if(TARGET SDL2::SDL2main)
    target_link_libraries(Singularity PRIVATE SDL2::SDL2main)
endif()
target_link_libraries(Singularity PRIVATE SDL2::SDL2)

if(MSVC)
    target_compile_definitions(Singularity PRIVATE _CRT_SECURE_NO_WARNINGS)
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT Singularity)
    set_property(TARGET Singularity PROPERTY VS_DEBUGGER_WORKING_DIRECTORY $<TARGET_FILE_DIR:Singularity>)
endif()

# The app loads shaders, textures and models from "res/" relative to the
# working directory, so copy them next to the executable after each build.
add_custom_command(TARGET Singularity POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${APP_DIR}/res $<TARGET_FILE_DIR:Singularity>/res
    COMMENT "Copying resources next to the executable")

# ---------------------------------------------------------------------------
# Tests
# ---------------------------------------------------------------------------
include(CTest)
if(BUILD_TESTING)
    add_executable(MathTests ${CMAKE_CURRENT_SOURCE_DIR}/tests/MathTests.cpp)
    target_link_libraries(MathTests PRIVATE SingularityMath)
    add_test(NAME MathTests COMMAND MathTests)
endif()
