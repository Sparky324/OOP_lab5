cmake_minimum_required(VERSION 3.15)
project(IteratorAllocatorLab VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

if(NOT TARGET gtest)
    include(FetchContent)
    
    set(FETCHCONTENT_QUIET OFF)
    
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG release-1.12.1 
        
        # URL https://github.com/google/googletest/archive/refs/tags/release-1.12.1.tar.gz
    )
    
    if(WIN32)
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    endif()
    
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(main src/main.cpp src/memory_pool.cpp)
target_include_directories(main PRIVATE include)

add_executable(run_tests tests/test_queue.cpp src/memory_pool.cpp)
target_include_directories(run_tests PRIVATE include)
target_link_libraries(run_tests gtest gtest_main)

include(GoogleTest)
gtest_discover_tests(run_tests)