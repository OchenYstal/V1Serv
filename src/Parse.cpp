#include "Protocol.hpp"
#include "Response.hpp"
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
    else if(token == "STAT_USERS")
    cmd.type = CommandType::StatUsers;
    else if(token == "PING")
    cmd.type = CommandType::Ping;
    else 
    cmd.type = CommandType::Unknown;

    while (iss >> token)
    {
        auto pos = token.find("=");
        if(pos == std::string::npos)
        {
            continue;
        }
    
        std::string key = token.substr(0, pos);
        std::string value = token.substr(pos + 1);
        cmd.args[key] = value;
    }
    return cmd;
}

Response ResponseParser::parse(const std::string& input)
{
    std::istringstream iss(input);
    std::string status;

    iss >> status;
    
    std::string rest;
    std::getline(iss, rest); 

    if (!rest.empty() && rest[0] == ' ')
        rest.erase(0, 1);

    if (status == "OK") {
        return { ResponseStatus::Ok, rest };
    }
    else if (status == "ERR") {
        return { ResponseStatus::Error, rest };
    }
    else if (status == "DATA") {
        return { ResponseStatus::Data, rest };
    }
    else {
        
        return { ResponseStatus::Error, "Invalid response format" };
    }
    return {ResponseStatus::Error, "I dont now"};
}
