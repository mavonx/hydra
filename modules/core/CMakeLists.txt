add_library(hydra_core INTERFACE)
target_include_directories(hydra_core INTERFACE include)

add_executable(hydra_core_tests
    tests/file_size_test.cpp
)
target_link_libraries(hydra_core_tests PRIVATE hydra_core GTest::gtest_main)
hydra_enable_warnings(hydra_core_tests)
gtest_discover_tests(hydra_core_tests)
