#pragma once 
#include "BaseData.hpp"
#include <iostream>
#include "Protocol.hpp"
#include "Response.hpp"


class CLService
{
    public:
    Response handle(const Command& cmd);
    Response HandleAddUser(const Command& cmd);
    Response HandleDelUser(const Command& cmd);
    Response HandleStatUser();
    Response HandlePing();
    private:
    Response resp;
};

struct StatAccumulator {
    std::string result;
};




