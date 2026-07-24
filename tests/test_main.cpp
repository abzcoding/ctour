// CTour Test Suite using Google Test
// Compatible with neotest-gtest for Neovim integration

import ctour;

#include <gtest/gtest.h>

#include <string>

// Test fixture for CTour tests (optional, for shared setup/teardown)
class CTourTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code before each test
    }

    void TearDown() override {
        // Cleanup code after each test
    }
};

// Basic arithmetic tests
TEST(BasicArithmetic, Addition) {
    EXPECT_EQ(4, 2 + 2);
    EXPECT_EQ(0, -1 + 1);
    EXPECT_EQ(100, 50 + 50);
}

TEST(BasicArithmetic, Subtraction) {
    EXPECT_EQ(0, 5 - 5);
    EXPECT_EQ(-1, 0 - 1);
    EXPECT_EQ(50, 100 - 50);
}

TEST(BasicArithmetic, Multiplication) {
    EXPECT_EQ(6, 2 * 3);
    EXPECT_EQ(0, 0 * 100);
    EXPECT_EQ(-6, -2 * 3);
}

// String operation tests
TEST(StringOperations, Concatenation) {
    std::string hello = "Hello";
    std::string world = "World";
    EXPECT_EQ("HelloWorld", hello + world);
}

TEST(StringOperations, Length) {
    std::string test = "Hello";
    EXPECT_EQ(5, test.length());
    EXPECT_TRUE(test.size() == 5);
}

TEST(StringOperations, Empty) {
    std::string empty;
    EXPECT_TRUE(empty.empty());
    EXPECT_EQ(0, empty.size());
}

// Boolean logic tests
TEST(BooleanLogic, BasicAssertions) {
    EXPECT_TRUE(true);
    EXPECT_FALSE(false);
    EXPECT_TRUE(1 == 1);
    EXPECT_FALSE(1 == 2);
}

TEST(BooleanLogic, Negation) {
    EXPECT_TRUE(!false);
    EXPECT_FALSE(!true);
}

TEST(CTourModule, ExportsPublicApi) {
    EXPECT_EQ(ctour::VERSION, "0.1.0");
    EXPECT_EQ(ctour::greet("CTour"), "Hello, CTour!");
    EXPECT_DOUBLE_EQ(ctour::square(2.4), 5.76);
    EXPECT_DOUBLE_EQ(ctour::nth(2.0, ctour::Exponent{3}), 8.0);
}

// Test using fixture
TEST_F(CTourTest, FixtureExample) {
    // This test uses the CTourTest fixture
    EXPECT_TRUE(true);
}

// Parameterized test example
class AdditionTest : public ::testing::TestWithParam<std::tuple<int, int, int>> {};

TEST_P(AdditionTest, AddsCorrectly) {
    auto [a, b, expected] = GetParam();
    EXPECT_EQ(expected, a + b);
}

INSTANTIATE_TEST_SUITE_P(
    AdditionValues,
    AdditionTest,
    ::testing::Values(
        std::make_tuple(1, 1, 2),
        std::make_tuple(2, 3, 5),
        std::make_tuple(-1, 1, 0),
        std::make_tuple(0, 0, 0)
    )
);

