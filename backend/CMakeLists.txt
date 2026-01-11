cmake_minimum_required(VERSION 3.10)
project(BlackHoleOrbits CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 march=native -DNDEBUG")

find_package(Threads)

include_directories(
  ${CMAKE_SOURCE_DIR}/include
  ${CMAKE_SOURCE_DIR}/include/cpp-httplib
  ${CMAKE_SOURCE_DIR}/include/json/include
)

add_executable(orbits
  src/main.cpp
  src/solver.cpp
  src/nonlinear.cpp
  src/kerr.cpp
)

target_include_directories(orbits PRIVATE ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(orbits PRIVATE Threads::Threads)
