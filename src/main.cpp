#include <iomanip>
#include <iostream>
#include <vector>
#include "../src/include/utils.h"
#include "include/task1.h"


int main()
{
    try
    {
        Parser p("../test_config.xml");
        p.parsePorts();
        p.parseVlans();
        std::vector<std::string> servers = GetServersList("../src/servers.txt");
        std::cout << "Servers ip:" << std::endl;
        for (const auto& server : servers)
        {
            std::cout << std::setw(16) << server << '\n';
        }
        AddServer("../src/servers.txt", "192.0.0.1");
        DeleteServer("../src/servers.txt", "1.1.1.1");
        MessageType type = StringToMessageTypeCast("session");
        std::cout << MessageTypeToStringCast(type);

    } catch (const std::runtime_error& exception)
    {
        std::cerr << "Error: " << exception.what() << std::endl;
    }


}
