#include <gtest/gtest.h>
#include "../include/task1.h"
#include "../include/utils.h"

TEST(Task1, ParsePortsAndVlans)
{
    EXPECT_NO_THROW({
        Parser p("../test_config.xml");
        p.parsePorts(true);
        p.parseVlans(true);
    });
}

TEST(Task2, AddAndGetServer) {
    const std::string path = "../src/servers.txt";
    std::ofstream(path).close();

    EXPECT_TRUE(AddServer(path, "192.168.1.1"));
    EXPECT_FALSE(AddServer(path, "999.999.999.999"));

    auto servers = GetServersList(path);
    ASSERT_EQ(servers.size(), 1);
    EXPECT_EQ(servers[0], "192.168.1.1");
}

TEST(Task2, DeleteServer) {
    const std::string path = "../src/servers.txt";
    std::ofstream(path) << "192.168.1.1\n192.168.1.2\n";

    EXPECT_NO_THROW(DeleteServer(path, "192.168.1.1"));
    const auto servers = GetServersList(path);
    ASSERT_EQ(servers.size(), 1);
    EXPECT_EQ(servers[0], "192.168.1.2");
}

TEST(Task3, StringToEnum) {
    EXPECT_EQ(StringToMessageTypeCast("system"), MessageType::system);
    EXPECT_EQ(StringToMessageTypeCast("server"), MessageType::server);
    EXPECT_EQ(StringToMessageTypeCast("session"), MessageType::session);
    EXPECT_THROW(StringToMessageTypeCast("invalid"), std::runtime_error);
}

TEST(Task3, EnumToString) {
    EXPECT_EQ(MessageTypeToStringCast(MessageType::system), "system");
    EXPECT_EQ(MessageTypeToStringCast(MessageType::server), "server");
    EXPECT_EQ(MessageTypeToStringCast(MessageType::session), "session");
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}