#include <gtest/gtest.h>

#include "JsonThor.h"
#include "Serialize.h"
#include "CustomSerializer.h"

#include <variant>
#include <string>

using SerializableId                = std::variant<std::string, long>;
struct SerializableIdExtension
{
    SerializableId          value;
    int                     type;

    operator SerializableId&()              {return value;}
    operator SerializableId const&() const  {return value;}
};

template<typename T>
struct BlockOne
{
    T                   id;
    std::string         method;
    long                core;
};

template<typename Input, typename Output = Input>
class IdSerializerTemplate: public ThorsAnvil::Serialize::SerializeVariant<Input, Output>
{
    public:
        static void readCustom(ThorsAnvil::Serialize::DeSerializer& /*parent*/, ThorsAnvil::Serialize::ParserInterface& parser, Input& inObject)
        {
            Output& object = static_cast<Output&>(inObject);
            ThorsAnvil::Serialize::ParserToken    tokenType = parser.getToken();
            switch (parser.peekType())
            {
                case ThorsAnvil::Serialize::ValueType::Number:  {long value;        parser.getValue(value);object = value;break;}
                case ThorsAnvil::Serialize::ValueType::String:  {std::string value; parser.getValue(value);object = value;break;}
                default:
                    ThorsLogAndThrowDebug(std::runtime_error, "ThorsAnvil::Nisse::MCP::IdSerializer", "readCustom", "Expected integer or string for id");
            }
        }
};

using IdSerializer = IdSerializerTemplate<SerializableId>;
using IdSerializerExtension = IdSerializerTemplate<SerializableIdExtension, SerializableId>;
ThorsAnvil_MakeTraitCustomSerialize(SerializableId, IdSerializer);
ThorsAnvil_MakeTraitCustomSerialize(SerializableIdExtension, IdSerializerExtension);
ThorsAnvil_Template_MakeTrait(1, BlockOne, id, method, core);


TEST(CustomSerializeTest, GetLongId)
{
    std::string_view    input = "10";
    SerializableId      id  = 0;

    input >> ThorsAnvil::Serialize::jsonImporter(id);

    EXPECT_EQ(10, std::get<long>(id));
}

TEST(CustomSerializeTest, GetLongIdExtension)
{
    std::string_view    input = "10";
    SerializableIdExtension      id  = {0, 2};

    input >> ThorsAnvil::Serialize::jsonImporter(id);

    EXPECT_EQ(10, std::get<long>(id.value));
    EXPECT_EQ(2, id.type);
}

TEST(CustomSerializeTest, GetStringId)
{
    std::string_view    input = R"json("Discover")json";
    SerializableId      id  = 0;

    input >> ThorsAnvil::Serialize::jsonImporter(id);

    EXPECT_EQ("Discover", std::get<std::string>(id));
}

TEST(CustomSerializeTest, GetStringIdExtension)
{
    std::string_view    input = R"json("Discover")json";
    SerializableIdExtension      id  = {0, 4};

    input >> ThorsAnvil::Serialize::jsonImporter(id);

    EXPECT_EQ("Discover", std::get<std::string>(id.value));
    EXPECT_EQ(4, id.type);
}

TEST(CustomSerializeTest, BlockOneWithLongId)
{
    std::string_view    input = R"json({"id":10,"method":"this/thing","core":12})json";
    BlockOne<SerializableId>            data{0, "", 0};

    input >> ThorsAnvil::Serialize::jsonImporter(data);

    EXPECT_EQ(10, std::get<long>(data.id));
    EXPECT_EQ("this/thing", data.method);
    EXPECT_EQ(12, data.core);
}

TEST(CustomSerializeTest, BlockOneWithLongIdExtension)
{
    std::string_view    input = R"json({"id":10,"method":"this/thing","core":12})json";
    BlockOne<SerializableIdExtension>            data{{0,8}, "", 0};

    input >> ThorsAnvil::Serialize::jsonImporter(data);

    EXPECT_EQ(10, std::get<long>(data.id.value));
    EXPECT_EQ(8, data.id.type);
    EXPECT_EQ("this/thing", data.method);
    EXPECT_EQ(12, data.core);
}

TEST(CustomSerializeTest, BlockOneWithStringId)
{
    std::string_view   input = R"json({"id":"Discover","method":"this/thing","core":12})json";
    BlockOne<SerializableId>            data{0, "", 0};

    input >> ThorsAnvil::Serialize::jsonImporter(data);

    EXPECT_EQ("Discover", std::get<std::string>(data.id));
    EXPECT_EQ("this/thing", data.method);
    EXPECT_EQ(12, data.core);
}
TEST(CustomSerializeTest, BlockOneWithStringIdExtension)
{
    std::string_view   input = R"json({"id":"Discover","method":"this/thing","core":12})json";
    BlockOne<SerializableIdExtension>            data{{0,5}, "", 0};

    input >> ThorsAnvil::Serialize::jsonImporter(data);

    EXPECT_EQ("Discover", std::get<std::string>(data.id.value));
    EXPECT_EQ(5, data.id.type);
    EXPECT_EQ("this/thing", data.method);
    EXPECT_EQ(12, data.core);
}
