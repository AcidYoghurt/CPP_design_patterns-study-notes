cmake_minimum_required(VERSION 4.0)
project(VisitorMode)

set(CMAKE_CXX_STANDARD 14)

add_executable(main
        main.cpp
        Visitor.cpp
)

target_include_directories(main PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)