#include <iostream>

#include "hydra/core/summary.hpp"
#include "hydra/filesystem/file_info.hpp"
#include "hydra/reader/csv_reader.hpp"
#include "hydra/renderer/dashboard.hpp"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: hydra <file.csv>\n";
        return 1;
    }

    const std::string_view csv_path = argv[1];

    if (!hydra::exists(csv_path)) {
        std::cerr << "Error: file does not exist: " << csv_path << "\n";
        return 1;
    }

    if (hydra::is_directory(csv_path)) {
        std::cerr << "Error: path is a directory: " << csv_path << "\n";
        return 1;
    }

    if (!hydra::has_extension(csv_path, ".csv")) {
        std::cerr << "Error: file must be a .csv file: " << csv_path << "\n";
        return 1;
    }

    if (!hydra::is_readable_file(csv_path)) {
        std::cerr << "Error: could not open file: " << csv_path << "\n";
        return 1;
    }

    const hydra::Summary summary{
        std::string(csv_path),
        hydra::get_file_size(csv_path),
        hydra::count_csv_rows(csv_path),
        hydra::get_csv_headers(csv_path)
    };

    hydra::render(summary);

    return 0;
}
