cmake_minimum_required(VERSION 4.0)
project(Singleton)

set(CMAKE_CXX_STANDARD 14)

add_executable(main main.cpp)

add_library(
        GeneratorMode
        ShipModel.cpp
        ShipBuilderSystem.cpp
        Director.cpp
)

target_include_directories(
        GeneratorMode
        PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(main PRIVATE GeneratorMode)
