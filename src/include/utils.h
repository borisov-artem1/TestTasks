#pragma once
#include <iostream>
#include <unordered_map>
#include <fstream>
#include <vector>
#include <algorithm>

enum class MessageType
{
    system,
    server,
    session
};

std::vector<std::string> GetServersList(const std::string& filename);
bool AddServer(const std::string& path, const std::string& ip);
void DeleteServer(const std::string& path, const std::string& ip);
std::string MessageTypeToStringCast(const MessageType& msgType);
MessageType StringToMessageTypeCast(const std::string& msgType);