cmake_minimum_required(VERSION 3.28)
project(hydra)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    ftxui
    URL https://github.com/ArthurSonzogni/FTXUI/archive/refs/tags/v7.0.3.tar.gz
)
FetchContent_MakeAvailable(ftxui)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

file(GLOB_RECURSE CORE_SOURCES "src/*.cpp")
file(GLOB_RECURSE TEST_SOURCES "tests/*.cpp")
list(REMOVE_ITEM CORE_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

add_library(hydra_core ${CORE_SOURCES})
target_include_directories(hydra_core PUBLIC include)
target_link_libraries(hydra_core PRIVATE ftxui::ftxui)

add_executable(hydra src/main.cpp)
target_link_libraries(hydra PRIVATE hydra_core)

add_executable(hydra_tests ${TEST_SOURCES})
target_link_libraries(hydra_tests PRIVATE hydra_core GTest::gtest_main)
gtest_discover_tests(hydra_tests)
