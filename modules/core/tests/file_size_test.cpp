#include <gtest/gtest.h>

#include "hydra/core/file_size.hpp"

TEST(FileSizeTest, DefaultsToZeroBytes) {
    const hydra::FileSize file_size;

    EXPECT_EQ(file_size.value, 0.0);
    EXPECT_EQ(file_size.unit, "B");
}

TEST(FileSizeTest, StoresGivenValueAndUnit) {
    const hydra::FileSize file_size{1.5, "KB"};

    EXPECT_EQ(file_size.value, 1.5);
    EXPECT_EQ(file_size.unit, "KB");
}

TEST(FileSizeTest, UnitDefaultsToBytesWhenOnlyValueIsGiven) {
    const hydra::FileSize file_size{512.0};

    EXPECT_EQ(file_size.value, 512.0);
    EXPECT_EQ(file_size.unit, "B");
}

TEST(FileSizeTest, ValueDefaultsToZeroWhenOnlyUnitIsGiven) {
    const hydra::FileSize file_size{.unit = "MB"};

    EXPECT_EQ(file_size.value, 0.0);
    EXPECT_EQ(file_size.unit, "MB");
}
