cmake_minimum_required(VERSION 3.21)

project(nbody LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(
  ${PROJECT_NAME}
  src/main.cpp
  src/physics.cpp
  src/config.cpp
  src/quadtree.cpp
)

target_include_directories(
  ${PROJECT_NAME} PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
  target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
  target_compile_options(
    ${PROJECT_NAME} PRIVATE
    -Wall -Wextra -Wpedantic
    # Profile build: same -O level as Release, with usable perf stacks
    "$<$<CONFIG:RelWithDebInfo>:-O3;-fno-omit-frame-pointer>"
  )
endif()
