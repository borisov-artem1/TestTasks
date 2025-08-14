#include "../include/utils.h"


std::string MessageTypeToStringCast(const MessageType& msgType)
{
    switch (msgType)
    {
    case MessageType::server:
        return "server";
    case MessageType::session:
        return "session";
    case MessageType::system:
        return "system";
    }
    throw std::runtime_error("Invalid message type");
}

MessageType StringToMessageTypeCast(const std::string& msgType)
{
    static const std::unordered_map<std::string, MessageType> messages = {
        {"system", MessageType::system },
        {"server", MessageType::server },
        {"session", MessageType::session},
    };

    if (!messages.contains(msgType))
    {
        throw std::runtime_error("Invalid message type");
    }
    return messages.find(msgType)->second;
}