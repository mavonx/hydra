#pragma once

#include <string_view>

#include "hydra/core/file_size.hpp"

namespace hydra {
    // True when `path` exists on disk (any kind of entry).
    bool exists(std::string_view path);

    // True when `path` points to a directory entity on disk.
    bool is_directory(std::string_view path);

    // True when `path` ends with `extension` (case-insensitive).
    bool has_extension(std::string_view path, std::string_view extension);

    // True when `path` is an existing regular file that can be opened for reading.
    bool is_readable_file(std::string_view path);

    // Returns file size in GB, MB, KB and B.
    FileSize get_file_size(std::string_view path);
}
