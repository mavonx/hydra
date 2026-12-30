#pragma once

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>

namespace hydra::testing {
    // Gives each test its own empty directory, removed when the test ends.
    class TempDirTest : public ::testing::Test {
    protected:
        void SetUp() override {
            const auto* info = ::testing::UnitTest::GetInstance()->current_test_info();
            dir_ = std::filesystem::path(::testing::TempDir()) /
                   (std::string("hydra_") + info->test_suite_name() + "_" + info->name());
            std::filesystem::remove_all(dir_);
            std::filesystem::create_directories(dir_);
        }

        void TearDown() override {
            std::error_code ec;
            std::filesystem::remove_all(dir_, ec);
        }

        std::string path(const std::string& name) const {
            return (dir_ / name).string();
        }

        std::string create_file(const std::string& name, const std::string& content = "") const {
            const std::string file_path = path(name);
            std::ofstream file(file_path, std::ios::binary);
            file << content;
            file.close();
            EXPECT_TRUE(file) << "could not create " << file_path;
            return file_path;
        }

        std::filesystem::path dir_;
    };
}
