cmake_minimum_required(VERSION 3.16)

project(GammaSpectroscopySim)

find_package(Geant4 REQUIRED ui_all vis_all)

include_directories(${Geant4_INCLUDE_DIRS})
include_directories(include)

include_directories(include)

file(GLOB sources src/*.cc)
file(GLOB headers include/*.hh)

add_executable(GammaSpectroscopySim
    GammaSpectroscopySim.cc
    ${sources}
    ${headers}
)
target_link_libraries(GammaSpectroscopySim ${Geant4_LIBRARIES})