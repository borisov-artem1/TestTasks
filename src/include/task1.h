#pragma once

#include "../../lib_xml/pugixml.hpp"
#include <iostream>

class Parser
{
public:
    explicit Parser(const std::string& path);
    Parser(const Parser& other) = delete;
    Parser& operator=(const Parser& other) = delete;
    void parsePorts(bool Debug = false);
    void parseVlans(bool Debug = false);
private:
    pugi::xml_document doc;
    pugi::xml_parse_result result;
};
