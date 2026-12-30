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

function(hydra_enable_warnings target)
    target_compile_options(${target} PRIVATE
        $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall;-Wextra>
        $<$<CXX_COMPILER_ID:MSVC>:/W4>)
endfunction()

add_subdirectory(modules/core)
add_subdirectory(modules/filesystem)
add_subdirectory(modules/reader)
add_subdirectory(modules/testing)

file(GLOB_RECURSE LEGACY_SOURCES CONFIGURE_DEPENDS "src/*.cpp")
file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS "tests/*.cpp")
list(REMOVE_ITEM LEGACY_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

add_library(hydra_legacy ${LEGACY_SOURCES})
target_include_directories(hydra_legacy PUBLIC include)
target_link_libraries(hydra_legacy PUBLIC hydra_core PRIVATE ftxui::ftxui)
hydra_enable_warnings(hydra_legacy)

add_executable(hydra src/main.cpp)
target_link_libraries(hydra PRIVATE hydra_legacy hydra_filesystem hydra_reader)

add_executable(hydra_tests ${TEST_SOURCES})
target_link_libraries(hydra_tests PRIVATE hydra_legacy GTest::gtest_main)
gtest_discover_tests(hydra_tests)
