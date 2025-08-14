#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>

std::vector<std::string> GetServersList(const std::string& filename)
{
    std::ifstream file(filename);
    std::vector<std::string> serversList;
    if (!file.is_open())
    {
        throw std::runtime_error("Error while open file");
    }

    std::string server;
    while (std::getline(file, server))
    {
        if (!server.empty())
            serversList.push_back(server);
    }
    return serversList;
}

bool isValidIP(const std::string& ip)
{
    std::string currNum;
    for (auto it = ip.begin(); it < ip.end(); ++it)
    {
        if (*it == '.')
        {
            int octet = std::atoi(currNum.c_str());
            if (octet > 255 || octet < 0)
            {
                return false;
            }
            currNum = "";
        } else
        {
            currNum += *it;
        }
    }
    return true;
}

bool AddServer(const std::string& path, const std::string& ip)
{
    std::ofstream file(path, std::ios::app);
    if (!file.is_open())
    {
        throw std::runtime_error("Invalid path");
    }

    if (isValidIP(ip))
    {
        file << ip << '\n';
        return true;
    }

    return false;
}

void DeleteServer(const std::string& path, const std::string& ip)
{
    std::vector<std::string> servers = GetServersList(path);
    servers.erase(std::ranges::remove(servers, ip).begin(), servers.end());

    std::ofstream file(path);
    if (!file.is_open())
    {
        throw std::runtime_error("Invalid path");
    }

    for (const auto& server : servers)
    {
        file << server << '\n';
    }
}
