#pragma once
#include <iostream>
#include "Response.hpp"
#include <unordered_map>

enum class CommandType
{
    AddUser,
    DelUser,
    StatUsers,
    Ping,
    Unknown 
};
struct Command
{
    std::string name;
    CommandType type;
    std::unordered_map<std::string, std::string> args;
};

class Parse
{
    public:
    Command parse(const std::string& input);
};


class ResponseParser {
public:
    Response parse(const std::string& input);
};
