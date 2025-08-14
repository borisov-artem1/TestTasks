#include "../include/task1.h"

#include <iomanip>

Parser::Parser(const std::string& path) {

    result = doc.load_file(path.c_str());
    if (!result)
    {
        throw std::runtime_error("Ctor error, invalid path");
    }
}

void Parser::parsePorts(bool Debug)
{
    if (!Debug)
    {
        std::cout << "Ports config:\n";
    }
    pugi::xml_node ports = doc.child("ControlSystem").child("Ports");
    if (!ports)
    {
        throw std::runtime_error("Ports not found");
    }

    for (const auto& port : ports.children("Port"))
    {
        if (!port.attribute("ID") ||
            !port.child("Up") ||
            !port.child("AutoNegotiationEnabled") ||
            !port.child("AllowedSpeed_10M") ||
            !port.child("AllowedSpeed_100M") ||
            !port.child("AllowedSpeed_1G") ||
            !port.child("AllowedSpeed_10G"))
        {
            throw std::runtime_error("The port structure is incomplete");
        }
        if (!Debug)
        {
            std::cout << "Port ID: " << std::setw(3) << port.attribute("ID").value()
                  << " | Up: " << std::setw(4) << port.child("Up").child_value()
                  << " | AutoNegotiationEnabled: " << std::setw(4) << port.child("AutoNegotiationEnabled").child_value()
                  << " | AllowedSpeed_10M: "  << std::setw(4) << port.child("AllowedSpeed_10M").child_value()
                  << " | AllowedSpeed_100M: " << std::setw(4) << port.child("AllowedSpeed_100M").child_value()
                  << " | AllowedSpeed_1G: "   << std::setw(4) << port.child("AllowedSpeed_1G").child_value()
                  << " | AllowedSpeed_10G: "  << std::setw(4) << port.child("AllowedSpeed_10G").child_value()
                  << std::endl;
        }
    }
}

void Parser::parseVlans(bool Debug)
{
    if (!Debug)
    {
        std::cout << "Vlans list:\n";
    }
    pugi::xml_node vlans = doc.child("ControlSystem")
                              .child("Vlans")
                              .child("defVlans");

    if (!vlans)
    {
        throw std::runtime_error("defVlans not found");
    }

    for (const auto& vlan : vlans.children("port"))
    {
        if (!vlan.attribute("ID") ||
            !vlan.child("vlan"))
        {
            throw std::runtime_error("Incomplete structure");
        }

        if (!Debug)
        {
            std::cout << "Port ID: " << std::setw(3) << vlan.attribute("ID").value()
                  << " | Vlan: " << std::setw(3) << vlan.child("vlan").child_value()
                  << std::endl;
        }
    }
}

