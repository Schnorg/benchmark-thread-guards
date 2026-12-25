cmake_minimum_required(VERSION 3.16)
project(test_tls_perf LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(main
    main.cpp
    node.cpp
    thread_safe.cpp
    error_macros.cpp
)

target_link_libraries(main PRIVATE Threads::Threads)
target_compile_options(main PRIVATE -g)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()