#include <gtest/gtest.h>
#include "JsonThor.h"
#include "YamlThor.h"
#include "BsonThor.h"
#include "SerUtil.h"

#include <sstream>
#include <iostream>
#include <vector>
#include <list>
#include <map>
#include <span>
#include <ranges>

class MyRange
{
    std::vector<int>    data{1,2,3,4,5,6,7,8};
    public:
        std::size_t size() const    {return data.size();}
        auto begin() const          {return std::begin(data);}
        auto end()   const          {return std::end(data);}
};

TEST(RangeTest, rangeAsJsonArray)
{
    std::stringstream str;
    MyRange       range;

    str << ThorsAnvil::Serialize::jsonExporter(range);

    EXPECT_EQ("\n[1, 2, 3, 4, 5, 6, 7, 8]", str.str());
}

TEST(RangeTest, rangeAsJsonArrayRValue)
{
    std::stringstream str;

    str << ThorsAnvil::Serialize::jsonExporter(MyRange{});

    EXPECT_EQ("\n[1, 2, 3, 4, 5, 6, 7, 8]", str.str());
}

TEST(RangeTest, rangeAsJsonArrayStream)
{
    std::stringstream str;
    MyRange       range;

    str << ThorsAnvil::Serialize::jsonExporter(range, ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});

    EXPECT_EQ("[1,2,3,4,5,6,7,8]", str.str());
}

TEST(RangeTest, rangeAsJsonArrayStreamRValue)
{
    std::stringstream str;

    str << ThorsAnvil::Serialize::jsonExporter(MyRange{}, ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});

    EXPECT_EQ("[1,2,3,4,5,6,7,8]", str.str());
}

TEST(RangeTest, rangeAsYamlArray)
{
    std::stringstream str;
    MyRange       range;

    str << ThorsAnvil::Serialize::yamlExporter(range);

    EXPECT_EQ(R"(---
- 1
- 2
- 3
- 4
- 5
- 6
- 7
- 8
...
)", str.str());
}

TEST(RangeTest, rangeAsYamlArrayRValue)
{
    std::stringstream str;

    str << ThorsAnvil::Serialize::yamlExporter(MyRange{});

    EXPECT_EQ(R"(---
- 1
- 2
- 3
- 4
- 5
- 6
- 7
- 8
...
)", str.str());
}

TEST(RangeTest, rangeAsYamlArrayStream)
{
    std::stringstream str;
    MyRange       range;

    str << ThorsAnvil::Serialize::yamlExporter(range, ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});

    EXPECT_EQ("--- [1, 2, 3, 4, 5, 6, 7, 8]\n...\n", str.str());
}

TEST(RangeTest, rangeAsYamlArrayStreamRValue)
{
    std::stringstream str;

    str << ThorsAnvil::Serialize::yamlExporter(MyRange{}, ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});

    EXPECT_EQ("--- [1, 2, 3, 4, 5, 6, 7, 8]\n...\n", str.str());
}

TEST(RangeTest, rangeAsBsonArray)
{
    std::stringstream str;
    MyRange       range;

    str << ThorsAnvil::Serialize::bsonExporter(range);

    char result[] = "\x3d\x00\x00\x00"                  // 61
                "\x10" "0\x00"    "\x01\x00\x00\x00"    // 7
                "\x10" "1\x00"    "\x02\x00\x00\x00"    // 14
                "\x10" "2\x00"    "\x03\x00\x00\x00"    // 21
                "\x10" "3\x00"    "\x04\x00\x00\x00"    // 28
                "\x10" "4\x00"    "\x05\x00\x00\x00"    // 35
                "\x10" "5\x00"    "\x06\x00\x00\x00"    // 42
                "\x10" "6\x00"    "\x07\x00\x00\x00"    // 49
                "\x10" "7\x00"    "\x08\x00\x00\x00"    // 56
                "\x00"                                  // 57
                "\x00";                                 // Buffer for testing not expected result

    EXPECT_EQ(61, str.str().size());
    for (int loop = 0; loop < 61; ++loop) {
        std::cerr << "Loop: " << loop << "\n";
        EXPECT_EQ(result[loop], str.str()[loop]);
    }
}

TEST(RangeTest, rangeAsBsonArrayRValue)
{
    std::stringstream str;

    str << ThorsAnvil::Serialize::bsonExporter(MyRange{});

    char result[] = "\x3d\x00\x00\x00"                  // 61
                "\x10" "0\x00"    "\x01\x00\x00\x00"    // 7
                "\x10" "1\x00"    "\x02\x00\x00\x00"    // 14
                "\x10" "2\x00"    "\x03\x00\x00\x00"    // 21
                "\x10" "3\x00"    "\x04\x00\x00\x00"    // 28
                "\x10" "4\x00"    "\x05\x00\x00\x00"    // 35
                "\x10" "5\x00"    "\x06\x00\x00\x00"    // 42
                "\x10" "6\x00"    "\x07\x00\x00\x00"    // 49
                "\x10" "7\x00"    "\x08\x00\x00\x00"    // 56
                "\x00"                                  // 57
                "\x00";                                 // Buffer for testing not expected result

    EXPECT_EQ(61, str.str().size());
    for (int loop = 0; loop < 61; ++loop) {
        std::cerr << "Loop: " << loop << "\n";
        EXPECT_EQ(result[loop], str.str()[loop]);
    }
}

/* ------------------------------- Traits<std::ranges::range> ------------------------------- */
static_assert(ThorsAnvil::Serialize::Traits<MyRange>::type == ThorsAnvil::Serialize::TraitType::Array);
static_assert(ThorsAnvil::Serialize::Traits<std::span<int>>::type == ThorsAnvil::Serialize::TraitType::Array);
static_assert(ThorsAnvil::Serialize::Traits<std::string>::type == ThorsAnvil::Serialize::TraitType::Value);
static_assert(ThorsAnvil::Serialize::Traits<std::string_view>::type == ThorsAnvil::Serialize::TraitType::Value);
static_assert(std::is_base_of_v<ThorsAnvil::Serialize::ArrayLike<std::vector<int>, int>, ThorsAnvil::Serialize::Traits<std::vector<int>>>);

namespace RangeTraitTest
{
    // A user container with no Traits declared: picked up by Traits<std::ranges::range>.
    class Bag
    {
        std::list<int>  data;
        public:
            using value_type = int;
            auto begin() const              {return data.begin();}
            auto end()   const              {return data.end();}
            void push_back(int v)           {data.push_back(v);}
    };

    using EvenView = decltype(std::declval<std::vector<int>&>() | std::views::filter(std::declval<bool(*)(int)>()));
    inline bool isEven(int v) {return v % 2 == 0;}

    struct WithSpan
    {
        std::span<int const>    values;
    };
    struct WithView
    {
        EvenView                values;
    };
}
ThorsAnvil_MakeTrait(RangeTraitTest::WithSpan, values);
ThorsAnvil_MakeTrait(RangeTraitTest::WithView, values);

TEST(RangeTest, spanAsMember)
{
    std::vector<int>            src{1, 2, 3};
    RangeTraitTest::WithSpan    data{src};
    std::stringstream           str;

    str << ThorsAnvil::Serialize::jsonExporter(data, ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});

    EXPECT_EQ(R"({"values":[1,2,3]})", str.str());
}

TEST(RangeTest, filterViewAsMember)
{
    // filter_view is not const-iterable.
    std::vector<int>            src{1, 2, 3, 4, 5, 6};
    RangeTraitTest::WithView    data{src | std::views::filter(&RangeTraitTest::isEven)};
    std::stringstream           str;

    str << ThorsAnvil::Serialize::jsonExporter(data, ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});

    EXPECT_EQ(R"({"values":[2,4,6]})", str.str());
}

TEST(RangeTest, filterViewAsMemberBson)
{
    std::vector<int>            src{1, 2, 3, 4, 5, 6};
    RangeTraitTest::WithView    data{src | std::views::filter(&RangeTraitTest::isEven)};
    std::stringstream           str;

    str << ThorsAnvil::Serialize::bsonExporter(data);

    std::stringstream           input(str.str());
    std::map<std::string, std::vector<int>> result;
    input >> ThorsAnvil::Serialize::bsonImporter(result);

    EXPECT_EQ((std::vector<int>{2, 4, 6}), result["values"]);
}

TEST(RangeTest, temporaryViewJson)
{
    std::vector<int>    src{1, 2, 3, 4, 5, 6};
    std::stringstream   str;

    str << ThorsAnvil::Serialize::jsonExporter(src | std::views::transform([](int v){return v * 10;}),
                                               ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});

    EXPECT_EQ("[10,20,30,40,50,60]", str.str());
}

TEST(RangeTest, temporaryViewBson)
{
    std::vector<int>    src{1, 2, 3, 4, 5, 6};
    std::stringstream   str;

    str << ThorsAnvil::Serialize::bsonExporter(src | std::views::filter(&RangeTraitTest::isEven));

    std::vector<int>    result;
    str >> ThorsAnvil::Serialize::bsonImporter(result);
    EXPECT_EQ((std::vector<int>{2, 4, 6}), result);
}

TEST(RangeTest, userContainerRoundTrip)
{
    RangeTraitTest::Bag     bag;
    std::stringstream       str("[5,6,7]");

    str >> ThorsAnvil::Serialize::jsonImporter(bag);

    std::stringstream       out;
    out << ThorsAnvil::Serialize::jsonExporter(bag, ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    EXPECT_EQ("[5,6,7]", out.str());
}

/* ------------------------------- C Arrays ------------------------------- */
namespace RangeTraitTest
{
    struct WithCArray
    {
        int         values[3];
        int         grid[2][2];
    };
    struct WithSinglePass
    {
        std::ranges::istream_view<int>  values;
    };
}
ThorsAnvil_MakeTrait(RangeTraitTest::WithCArray, values, grid);
ThorsAnvil_MakeTrait(RangeTraitTest::WithSinglePass, values);

static_assert(ThorsAnvil::Serialize::Traits<int[3]>::type == ThorsAnvil::Serialize::TraitType::Array);
static_assert(ThorsAnvil::Serialize::Traits<char[4]>::type == ThorsAnvil::Serialize::TraitType::Invalid);
static_assert(ThorsAnvil::Serialize::Traits<std::ranges::istream_view<int>>::type == ThorsAnvil::Serialize::TraitType::Array);

TEST(RangeTest, cArrayTopLevelJson)
{
    int                 data[3] = {4, 5, 6};
    std::stringstream   str;

    str << ThorsAnvil::Serialize::jsonExporter(data, ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    EXPECT_EQ("[4,5,6]", str.str());

    int                 back[3] = {};
    str >> ThorsAnvil::Serialize::jsonImporter(back);
    EXPECT_EQ(4, back[0]);
    EXPECT_EQ(5, back[1]);
    EXPECT_EQ(6, back[2]);
}

TEST(RangeTest, cArrayMemberJsonRoundTrip)
{
    RangeTraitTest::WithCArray  data{{1, 2, 3}, {{4, 5}, {6, 7}}};
    std::stringstream           str;

    str << ThorsAnvil::Serialize::jsonExporter(data, ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    EXPECT_EQ(R"({"values":[1,2,3],"grid":[[4,5],[6,7]]})", str.str());

    RangeTraitTest::WithCArray  back{};
    str >> ThorsAnvil::Serialize::jsonImporter(back);
    EXPECT_EQ(1, back.values[0]);
    EXPECT_EQ(3, back.values[2]);
    EXPECT_EQ(4, back.grid[0][0]);
    EXPECT_EQ(7, back.grid[1][1]);
}

TEST(RangeTest, cArrayMemberBsonRoundTrip)
{
    RangeTraitTest::WithCArray  data{{1, 2, 3}, {{4, 5}, {6, 7}}};
    std::stringstream           str;

    str << ThorsAnvil::Serialize::bsonExporter(data);

    RangeTraitTest::WithCArray  back{};
    str >> ThorsAnvil::Serialize::bsonImporter(back);
    EXPECT_EQ(1, back.values[0]);
    EXPECT_EQ(3, back.values[2]);
    EXPECT_EQ(4, back.grid[0][0]);
    EXPECT_EQ(7, back.grid[1][1]);
}

TEST(RangeTest, cArrayTooManyElements)
{
    int                 back[3] = {};
    std::stringstream   str("[1,2,3,4]");

    ThorsAnvil::Serialize::ParserConfig config;
    config.catchExceptions = false;
    EXPECT_THROW(str >> ThorsAnvil::Serialize::jsonImporter(back, config), std::runtime_error);
}

TEST(RangeTest, singlePassRangeJson)
{
    std::stringstream   input("1 2 3 4");
    std::stringstream   str;

    str << ThorsAnvil::Serialize::jsonExporter(std::views::istream<int>(input), ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});

    EXPECT_EQ("[1,2,3,4]", str.str());
}

TEST(RangeTest, singlePassRangeMemberJson)
{
    std::stringstream               input("7 8 9");
    RangeTraitTest::WithSinglePass  data{std::views::istream<int>(input)};
    std::stringstream               str;

    str << ThorsAnvil::Serialize::jsonExporter(data, ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});

    EXPECT_EQ(R"({"values":[7,8,9]})", str.str());
}

TEST(RangeTest, singlePassRangeMemberBsonThrows)
{
    // bsonExporter(std::views::istream<int>(input)) is a compile time error.
    // When the single pass range is nested we can only detect it at runtime.
    std::stringstream               input("7 8 9");
    RangeTraitTest::WithSinglePass  data{std::views::istream<int>(input)};
    std::stringstream               str;

    ThorsAnvil::Serialize::PrinterConfig config;
    config.catchExceptions = false;
    EXPECT_THROW(str << ThorsAnvil::Serialize::bsonExporter(data, config), std::runtime_error);
}
