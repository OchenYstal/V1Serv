#include "Protocol.hpp"
#include <sstream>
#include <string>

Command Parse::parse(const std::string& input)
{
    Command cmd;
    cmd.type = CommandType::Unknown;

    std::istringstream iss(input);
    std::string token;

    if(!(iss >> token))
    {
        return cmd;
    }

    if(token == "ADD_USER")
    cmd.type = CommandType::AddUser;
    else if(token == "DEL_USER")
     cmd.type = CommandType::DelUser;
    else if(token == "STAT_USER")
    cmd.type = CommandType::StatUsers;
    else 
    cmd.type = CommandType::Unknown;

    while (iss >> token)
    {
        auto pos = token.find("=");
        if(pos == std::string::npos)
        continue;
    
        std::string key = token.substr(0, pos);
        std::string value = token.substr(pos + 1);
        cmd.args[key] = value;
    }
    return cmd;
}