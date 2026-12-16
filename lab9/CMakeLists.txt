cmake_minimum_required(VERSION 3.10)
project(lab9_perlin CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

include_directories(src)

# Support GLM on Ubuntu, Intel Mac, and Apple Silicon Mac
find_path(GLM_INCLUDE_DIR glm/glm.hpp
    PATHS
    /opt/homebrew/include
    /usr/local/include
    /usr/include
)

if(GLM_INCLUDE_DIR)
    include_directories(${GLM_INCLUDE_DIR})
else()
    message(FATAL_ERROR "GLM library not found!\n"
        "  - On Ubuntu / Debian: sudo apt install libglm-dev\n"
        "  - On macOS (Homebrew): brew install glm\n")
endif()

add_executable(demo src/demo.cpp)
add_executable(exercise src/exercise.cpp)
