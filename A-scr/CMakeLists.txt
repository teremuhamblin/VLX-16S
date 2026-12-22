cmake_minimum_required(VERSION 3.16)
project(VLX16S LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(vlx16s
    main.cpp
    core/Engine.cpp
    core/ECU.cpp
    io/Sensors.cpp
    io/Actuators.cpp
)
target_include_directories(vlx16s PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(vlx16s PRIVATE -Wall -Wextra)
