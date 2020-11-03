#include <gtest/gtest.h>
#include "dummy.h"

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}

TEST(dummy_test, Positive) {
  EXPECT_EQ(10, dummy::return_10());
}