add_executable(hydra main.cpp)
target_link_libraries(hydra PRIVATE hydra_filesystem hydra_reader hydra_renderer)
hydra_enable_warnings(hydra)
