cmake_minimum_required(VERSION 3.20)
project(montecarlo_1 CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#include(../common/cmake-common.cmake)

set(MUPARSERX_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(MUPARSERX_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)

add_subdirectory(external/muparserx)

include_directories(external/muparserx/parser)

file(GLOB SOURCES src/*.cpp)
add_executable(montecarlo_1
main.cpp
benchmarks.cpp
${SOURCES}
        integrators/integrator.hpp
        domains/hyperrectangle.hpp
        domains/hyperrectangle.tpp
        domains/polytope.hpp
        domains/polytope.tpp)

#Boost
find_package(Boost REQUIRED COMPONENTS iostreams filesystem system)

target_link_libraries(montecarlo_1
    PRIVATE
        Boost::iostreams
        Boost::filesystem
        Boost::system
        muparserx
)




