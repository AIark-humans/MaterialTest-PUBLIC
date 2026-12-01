cmake_minimum_required(VERSION 3.16)

project(materialTest LANGUAGES CXX)

find_package(Geant4 REQUIRED)

add_executable(matTest
    action.cc
    construction.cc
    detector.cc
    generator.cc
    matTest.cc
    physics.cc
)
target_compile_features(matTest PRIVATE cxx_std_17)
target_link_libraries(matTest PRIVATE ${Geant4_LIBRARIES})

add_custom_target(materialTest DEPENDS matTest)
