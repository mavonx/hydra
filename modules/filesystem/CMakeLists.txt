add_library(hydra_filesystem
    src/file_info.cpp
)
target_include_directories(hydra_filesystem PUBLIC include)
target_link_libraries(hydra_filesystem PUBLIC hydra_core)
hydra_enable_warnings(hydra_filesystem)

add_executable(hydra_filesystem_tests
    tests/file_info_test.cpp
)
target_link_libraries(hydra_filesystem_tests PRIVATE hydra_filesystem hydra_testing)
hydra_enable_warnings(hydra_filesystem_tests)
gtest_discover_tests(hydra_filesystem_tests)
