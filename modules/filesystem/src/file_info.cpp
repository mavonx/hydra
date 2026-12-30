#include <algorithm>
#include <array>
#include <cctype>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>

#include "hydra/filesystem/file_info.hpp"

namespace hydra {
    bool exists(std::string_view path) {
        std::error_code ec;
        return std::filesystem::exists(std::filesystem::path{std::string(path)}, ec);
    }

    bool is_directory(std::string_view path) {
        const std::filesystem::path dir_path{std::string(path)};
        std::error_code ec;
        return std::filesystem::is_directory(dir_path, ec) && !ec;
    }

    bool has_extension(std::string_view path, std::string_view extension) {
        if (path.size() < extension.size())
            return false;

        const std::string_view tail = path.substr(path.size() - extension.size());
        return std::equal(
            tail.begin(),
            tail.end(),
            extension.begin(),
            [] (char lhs, char rhs) {
                return std::tolower(static_cast<unsigned char>(lhs)) == std::tolower(static_cast<unsigned char>(rhs));
            }
        );
    }

    bool is_readable_file(std::string_view path) {
        const std::filesystem::path file_path{std::string(path)};

        std::error_code ec;
        if (!std::filesystem::is_regular_file(file_path, ec) || ec)
            return false;

        std::ifstream probe(file_path);
        return probe.good();
    }

    FileSize get_file_size(std::string_view path) {
        std::error_code ec;
        constexpr double base = 1024.0;
        constexpr std::array<std::string_view, 4> units{"B", "KB", "MB", "GB"};

        const auto bytes = std::filesystem::file_size(std::filesystem::path{std::string(path)}, ec);
        if(ec)
            return {0.00, units[0]};

        double size = static_cast<double>(bytes);
        std::size_t unit_index = 0;
        while (size >= base && unit_index < units.size() - 1) {
            size /= base;
            ++unit_index;
        }

        return {size, units[unit_index]};
    }
}
