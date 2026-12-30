#include <gtest/gtest.h>

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>

#include "hydra/filesystem/file_info.hpp"
#include "hydra/testing/temp_dir_test.hpp"

namespace {
    namespace fs = std::filesystem;

    constexpr std::uintmax_t kKiB = 1024;
    constexpr std::uintmax_t kMiB = 1024 * kKiB;
    constexpr std::uintmax_t kGiB = 1024 * kMiB;

    class FileInfoTest : public hydra::testing::TempDirTest {};

    class GetFileSizeTest : public hydra::testing::TempDirTest {
    protected:
        hydra::FileSize size_of(std::uintmax_t bytes) const {
            const std::string file_path = create_file("data.csv");
            std::filesystem::resize_file(file_path, bytes);
            return hydra::get_file_size(file_path);
        }
    };
}

TEST_F(FileInfoTest, ExistsIsTrueForFilesAndDirectories) {
    EXPECT_TRUE(hydra::exists(create_file("data.csv")));
    EXPECT_TRUE(hydra::exists(dir_.string()));
}

TEST_F(FileInfoTest, ExistsIsFalseForMissingPath) {
    EXPECT_FALSE(hydra::exists(path("missing.csv")));
    EXPECT_FALSE(hydra::exists(""));
}

TEST_F(FileInfoTest, IsDirectoryIsTrueForDirectory) {
    EXPECT_TRUE(hydra::is_directory(dir_.string()));
}

TEST_F(FileInfoTest, IsDirectoryIsFalseForFileOrMissingPath) {
    EXPECT_FALSE(hydra::is_directory(create_file("data.csv")));
    EXPECT_FALSE(hydra::is_directory(path("missing")));
}

TEST(HasExtensionTest, MatchesGivenExtension) {
    EXPECT_TRUE(hydra::has_extension("data.csv", ".csv"));
    EXPECT_TRUE(hydra::has_extension("some/dir/data.parquet", ".parquet"));
}

TEST(HasExtensionTest, IgnoresCaseOnBothSides) {
    EXPECT_TRUE(hydra::has_extension("DATA.CsV", ".csv"));
    EXPECT_TRUE(hydra::has_extension("data.csv", ".CSV"));
}

TEST(HasExtensionTest, RejectsOtherExtensions) {
    EXPECT_FALSE(hydra::has_extension("data.parquet", ".csv"));
    EXPECT_FALSE(hydra::has_extension("data.csv", ".parquet"));
    EXPECT_FALSE(hydra::has_extension("data.csv.gz", ".csv"));
    EXPECT_FALSE(hydra::has_extension("data.csvx", ".csv"));
}

TEST(HasExtensionTest, RejectsPathsWithoutExtension) {
    EXPECT_FALSE(hydra::has_extension("", ".csv"));
    EXPECT_FALSE(hydra::has_extension("csv", ".csv"));
    EXPECT_FALSE(hydra::has_extension("datacsv", ".csv"));
}

TEST_F(FileInfoTest, IsReadableFileIsTrueForRegularFile) {
    EXPECT_TRUE(hydra::is_readable_file(create_file("data.csv", "id,name\n1,a\n")));
}

TEST_F(FileInfoTest, IsReadableFileIsTrueForEmptyFile) {
    EXPECT_TRUE(hydra::is_readable_file(create_file("empty.csv")));
}

TEST_F(FileInfoTest, IsReadableFileIsFalseForDirectoryOrMissingPath) {
    EXPECT_FALSE(hydra::is_readable_file(dir_.string()));
    EXPECT_FALSE(hydra::is_readable_file(path("missing.csv")));
}

TEST_F(GetFileSizeTest, ReportsZeroBytesForEmptyFile) {
    const auto size = size_of(0);
    EXPECT_EQ(size.value, 0.0);
    EXPECT_EQ(size.unit, "B");
}

TEST_F(GetFileSizeTest, UsesBytesBelowOneKilobyte) {
    const auto size = size_of(kKiB - 1);
    EXPECT_EQ(size.value, 1023.0);
    EXPECT_EQ(size.unit, "B");
}

TEST_F(GetFileSizeTest, SwitchesToKilobytesAtTheBoundary) {
    const auto size = size_of(kKiB);
    EXPECT_EQ(size.value, 1.0);
    EXPECT_EQ(size.unit, "KB");
}

TEST_F(GetFileSizeTest, KeepsFractionalValue) {
    const auto size = size_of(kKiB + kKiB / 2);
    EXPECT_EQ(size.value, 1.5);
    EXPECT_EQ(size.unit, "KB");
}

TEST_F(GetFileSizeTest, UsesMegabytes) {
    const auto size = size_of(2 * kMiB);
    EXPECT_EQ(size.value, 2.0);
    EXPECT_EQ(size.unit, "MB");
}

TEST_F(GetFileSizeTest, UsesGigabytes) {
    const auto size = size_of(kGiB);
    EXPECT_EQ(size.value, 1.0);
    EXPECT_EQ(size.unit, "GB");
}

TEST_F(GetFileSizeTest, ReportsZeroBytesForMissingFile) {
    const auto size = hydra::get_file_size(path("missing.csv"));
    EXPECT_EQ(size.value, 0.0);
    EXPECT_EQ(size.unit, "B");
}
