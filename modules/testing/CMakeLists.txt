# Shared helpers for module tests. Never linked into the app.
add_library(hydra_testing INTERFACE)
target_include_directories(hydra_testing INTERFACE include)
target_link_libraries(hydra_testing INTERFACE GTest::gtest_main)
