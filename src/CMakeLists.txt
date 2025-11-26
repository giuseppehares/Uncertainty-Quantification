cmake_minimum_required(VERSION 3.20)
project(montecarlo_1 CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(../common/cmake-common.cmake)

file(GLOB SOURCES src/*.cpp)
add_executable(montecarlo_1
main.cpp
${SOURCES})

#Boost
find_package(Boost REQUIRED COMPONENTS iostreams filesystem system)

target_link_libraries(montecarlo_1
    PRIVATE
        Boost::iostreams
        Boost::filesystem
        Boost::system
)

find_package(Eigen3 3.3 REQUIRED NO_MODULE)

target_link_libraries(montecarlo_1
    PRIVATE
        Eigen3::Eigen
)


