add_library(hydra_renderer
    src/dashboard.cpp
)
target_include_directories(hydra_renderer PUBLIC include)
target_link_libraries(hydra_renderer PUBLIC hydra_core PRIVATE ftxui::ftxui)
hydra_enable_warnings(hydra_renderer)
