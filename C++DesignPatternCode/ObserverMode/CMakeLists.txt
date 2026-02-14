cmake_minimum_required(VERSION 4.0)
project(ObserverMode)

set(CMAKE_CXX_STANDARD 14)

add_executable(main main.cpp)

add_library(
        ObserverMode
        NewsAgency.cpp
)

target_include_directories(
        ObserverMode
        PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(main PRIVATE ObserverMode)
