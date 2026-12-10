#include <gtest/gtest.h>
#include <cctype>   // nvim-auto-include
#include "Traits.h"
#include "SerUtil.h"
#include "JsonThor.h"


TEST(VectorLikeMapTest, Output)
{
    std::vector<std::pair<std::string, int>>    simple{{"One", 1}, {"Two", 2}, {"Three", 3}, {"Four", 4}};
    std::string out;

    out << ThorsAnvil::Serialize::jsonExporter(simple);
    out.erase(std::remove_if(std::begin(out), std::end(out), [](char x){return std::isspace(x);}), std::end(out));
    EXPECT_EQ(R"({"One":1,"Two":2,"Three":3,"Four":4})", out);
}
TEST(VectorLikeMapTest, Input)
{
    std::string in = R"({"One":1,"Two":2,"Three":3,"Four":4})";

    std::vector<std::pair<std::string, int>>    dst;
    in >> ThorsAnvil::Serialize::jsonImporter(dst);

    ASSERT_EQ(4, std::size(dst));
    EXPECT_EQ("One",   dst[0].first);
    EXPECT_EQ("Two",   dst[1].first);
    EXPECT_EQ("Three", dst[2].first);
    EXPECT_EQ("Four",  dst[3].first);

    EXPECT_EQ(1,       dst[0].second);
    EXPECT_EQ(2,       dst[1].second);
    EXPECT_EQ(3,       dst[2].second);
    EXPECT_EQ(4,       dst[3].second);
}
