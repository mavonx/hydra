#pragma once

#include <string_view>

namespace hydra {
    struct FileSize {
        double value = 0.0;
        std::string_view unit = "B";
    };
}
