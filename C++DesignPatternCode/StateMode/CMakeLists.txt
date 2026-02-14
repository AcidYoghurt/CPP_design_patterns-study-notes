cmake_minimum_required(VERSION 4.0)
project(StateMode)

set(CMAKE_CXX_STANDARD 14)

add_executable(main main.cpp)

add_library(
        StateMode
        State.cpp
)

target_include_directories(
        StateMode
        PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(main PRIVATE StateMode)