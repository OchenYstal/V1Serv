#pragma once
#include <iostream>
#include <unordered_map>

enum class CommandType
{
    AddUser,
    DelUser,
    StatUsers,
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