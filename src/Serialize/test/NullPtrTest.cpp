#include <gtest/gtest.h>
#include "Traits.h"
#include "SerUtil.h"
#include "JsonThor.h"

namespace ThorsAnvil::Serialize
{
}


TEST(NullPtrTest, serialize)
{
    std::stringstream out;

    bool ok = false;
    if (out << ThorsAnvil::Serialize::jsonExporter(nullptr)) {
        ok = true;
    }
    EXPECT_TRUE(ok);
    EXPECT_EQ("null", out.str());
}
TEST(NullPtrTest, deserialize)
{
    std::stringstream in{"null"};

    std::nullptr_t value;
    bool ok = false;
    if (in >> ThorsAnvil::Serialize::jsonImporter(value)) {
        ok = true;
    }
    EXPECT_TRUE(ok);
}

