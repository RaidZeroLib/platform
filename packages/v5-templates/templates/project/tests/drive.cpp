#include "drive.hpp"

#include <gtest/gtest.h>

TEST(arcade, drives_straight) {
    Sides sides = arcade(0.5, 0);
    EXPECT_DOUBLE_EQ(sides.left, 0.5);
    EXPECT_DOUBLE_EQ(sides.right, 0.5);
}

TEST(arcade, turns_in_place) {
    Sides sides = arcade(0, 1);
    EXPECT_DOUBLE_EQ(sides.left, 1);
    EXPECT_DOUBLE_EQ(sides.right, -1);
}

TEST(arcade, scales_both_sides_down_together) {
    Sides sides = arcade(1, 1);
    EXPECT_DOUBLE_EQ(sides.left, 1);
    EXPECT_DOUBLE_EQ(sides.right, 0);
}
