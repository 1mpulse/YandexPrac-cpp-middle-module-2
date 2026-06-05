#include <gtest/gtest.h>

#include <limits>
#include <string>
#include <string_view>
#include <tuple>

#include "scan.hpp"

TEST(ScanTest, Test1) {
    auto result = stdx::scan<std::string>("number", "{}");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(std::get<0>(result->values()), "number");
}

TEST(ScanTest, Test2) {
    auto result = stdx::scan<int, std::string, double>("42 name 3.5", "{d} {s} {f}");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(std::get<0>(result->values()), 42);
    EXPECT_EQ(std::get<1>(result->values()), "name");
    EXPECT_DOUBLE_EQ(std::get<2>(result->values()), 3.5);
}

TEST(ScanTest, Test3) {
    auto result = stdx::scan<int, std::string>("id=15, user=alex", "id={d}, user={s}");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(std::get<0>(result->values()), 15);
    EXPECT_EQ(std::get<1>(result->values()), "alex");
}

TEST(ScanTest, Test4) {
    auto result = stdx::scan<int>(std::to_string(std::numeric_limits<int>::max()), "{d}");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(std::get<0>(result->values()), std::numeric_limits<int>::max());
}

TEST(ScanTest, Test5) {
    auto result = stdx::scan<double>("2.22507e-308", "{f}");

    ASSERT_TRUE(result.has_value());
    EXPECT_DOUBLE_EQ(std::get<0>(result->values()), 2.22507e-308);
}

TEST(ScanTest, Test6) {
    auto result = stdx::scan<int, int>("10", "{d}");

    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error().message, "invalid_count");
}

TEST(ScanTest, Test7) {
    auto result = stdx::scan<int>("abc", "{d}");

    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error().message, "invalid_input int");
}

TEST(ScanTest, Test8) {
    auto result = stdx::scan<unsigned int>("-10", "{u}");

    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error().message, "invalid_input int");
}

TEST(ScanTest, Test9) {
    auto too_large = std::to_string(static_cast<long long>(std::numeric_limits<int>::max()) + 1);
    auto result = stdx::scan<int>(too_large, "{d}");

    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error().message, "overflow int");
}

TEST(ScanTest, Test10) {
    auto result = stdx::scan<float>("1e100", "{f}");

    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error().message, "overflow float");
}

TEST(ScanTest, Test11) {
    auto result = stdx::scan<int>("10", "{f}");

    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error().message, "invalid_input int");
}

TEST(ScanTest, Test12) {
    auto result = stdx::scan<int>("10", "{d");

    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error().message, "Unformatted text in input and format string are different");
}

TEST(ScanTest, Test13) {
    auto result = stdx::scan<uint32_t>("10", "{d}");

    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error().message, "invalid_input int");
}

TEST(ScanTest, Test14) {
    auto result = stdx::scan<int>("id=10 tail", "id={d}");

    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error().message, "failed_parse int");
}

TEST(ScanTest, Test15) {
    auto result = stdx::scan<uint32_t>("15", "{u}");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(std::get<0>(result->values()), 15u);
}

TEST(ScanTest, Test16) {
    auto result = stdx::scan<std::string_view>("name", "{s}");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(std::get<0>(result->values()), "name");
}

TEST(ScanTest, Test17) {
    auto result = stdx::scan<const int, const std::string>("10 user", "{d} {s}");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(std::get<0>(result->values()), 10);
    EXPECT_EQ(std::get<1>(result->values()), "user");
}

TEST(ScanTest, Test18) {
    auto result = stdx::scan<int8_t, int16_t, int64_t>("-8 16 64", "{d} {d} {d}");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(std::get<0>(result->values()), static_cast<int8_t>(-8));
    EXPECT_EQ(std::get<1>(result->values()), static_cast<int16_t>(16));
    EXPECT_EQ(std::get<2>(result->values()), static_cast<int64_t>(64));
}

TEST(ScanTest, Test19) {
    auto result = stdx::scan<uint8_t, uint16_t, uint64_t>("8 16 64", "{u} {u} {u}");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(std::get<0>(result->values()), static_cast<uint8_t>(8));
    EXPECT_EQ(std::get<1>(result->values()), static_cast<uint16_t>(16));
    EXPECT_EQ(std::get<2>(result->values()), static_cast<uint64_t>(64));
}

TEST(ScanTest, Test20) {
    auto result = stdx::scan<const std::string_view>("user", "{s}");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(std::get<0>(result->values()), "user");
}

TEST(ScanTest, Test21) {
    auto result = stdx::scan<std::string>("", "{}");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(std::get<0>(result->values()), "");
}

TEST(ScanTest, Test22) {
    auto result = stdx::scan<int>("", "{}");

    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error().message, "invalid_input int");
}
