#pragma once

#include <string_view>
#include <string>
#include <vector>

#include "hydra/core/file_size.hpp"

namespace hydra {
    void render(
        std::string_view csv_path,
        FileSize file_size,
        std::size_t total_rows,
        const std::vector<std::string>& headers
    );
}
