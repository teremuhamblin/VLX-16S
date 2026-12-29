cmake_minimum_required(VERSION 3.16)
project(VLX16S VERSION 0.1.0 LANGUAGES CXX)

add_subdirectory(A-scr)

include(CTest)
if(BUILD_TESTING)
    add_executable(vlx16s_tests Tests/test_ecu.cpp)
    target_link_libraries(vlx16s_tests PRIVATE vlx16s_core)
    add_test(NAME vlx16s_tests COMMAND vlx16s_tests)
endif()
