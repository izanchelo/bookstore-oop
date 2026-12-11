#include <gtest/gtest.h>
#include "version.h"

TEST(SmokeTest, BasicAssertions) {
    EXPECT_EQ(bookstore::getBuildCheck(), 1);
    EXPECT_STREQ(bookstore::kVersion, "0.1.0");
}