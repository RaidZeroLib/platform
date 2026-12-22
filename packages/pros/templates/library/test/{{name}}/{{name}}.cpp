#include "{{name}}/{{name}}.hpp"

#include <gtest/gtest.h>

TEST({{name}}, converts_fractional_seconds) {
    EXPECT_DOUBLE_EQ({{name}}::to_seconds(1250), 1.25);
}
