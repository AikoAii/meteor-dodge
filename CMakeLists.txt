cmake_minimum_required(VERSION 3.20)
project(meteor_dodge LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(raylib REQUIRED)

add_executable(meteor_dodge
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Hazard.cpp
    src/ParticleSystem.cpp
)

target_include_directories(meteor_dodge PRIVATE include)
target_link_libraries(meteor_dodge PRIVATE raylib)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(meteor_dodge PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_executable(meteor_dodge_test
    tests/self_test.cpp
    src/Player.cpp
    src/Hazard.cpp
    src/ParticleSystem.cpp
)
target_include_directories(meteor_dodge_test PRIVATE include)
target_link_libraries(meteor_dodge_test PRIVATE raylib)
add_test(NAME self_test COMMAND meteor_dodge_test)
