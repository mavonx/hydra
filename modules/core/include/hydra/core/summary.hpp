#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "hydra/core/file_size.hpp"

namespace hydra {
    struct Summary {
        std::string path;
        FileSize file_size;
        std::size_t rows = 0;
        std::vector<std::string> headers;
    };
}
