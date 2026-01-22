#include "src/BaseData.hpp"
#include "src/Response.hpp"
#include "src/TUI.hpp"
#include "src/Master.hpp"
#include "src/Protocol.hpp"
#include "src/ClientService.hpp"




int main() 
{
    //TUI render;
    DataBase db;
    Server server;
    //server.Start();
    Command c;
    c.type = CommandType::AddUser;
    c.args["uuid"] = "abc";
    c.args["limit"] = "50";
    CLService service;
    Response add = service.HandleDelUser(c);
    std::string out = add.serialize();
    std::cout << out << std::endl;
    
}
