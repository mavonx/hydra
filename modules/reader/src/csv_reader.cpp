#include <fstream>
#include <string>
#include <vector>
#include <sstream>

#include "hydra/reader/csv_reader.hpp"

namespace hydra {
    std::size_t count_csv_rows(std::string_view path) {
        std::ifstream file(std::string{path}, std::ios::binary);
        if (!file.is_open())
            return 0;

        std::string line;
        if (!std::getline(file, line))
            return 0;

        std::size_t rows = 0;
        while (std::getline(file, line))
            rows++;

        return rows;
    }

    std::vector<std::string> get_csv_headers(std::string_view path) {
        std::ifstream file(std::string{path}, std::ios::binary);
        if (!file.is_open()) {
            return {};
        }

        std::string line;
        if (!std::getline(file, line)) {
            return {};
        }

        std::stringstream ss(line);
        std::string column;
        std::vector<std::string> headers;
        while (std::getline(ss, column, ',')) {
            headers.push_back(column);
        }

        return headers;
    }
}
