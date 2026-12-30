add_library(hydra_reader
    src/csv_reader.cpp
)
target_include_directories(hydra_reader PUBLIC include)
hydra_enable_warnings(hydra_reader)
