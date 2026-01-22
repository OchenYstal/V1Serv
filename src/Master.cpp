#include "Master.hpp"
#include "Protocol.hpp"

Server::Server()
{
    server = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9571); 
    addr.sin_addr.s_addr = INADDR_ANY;
    if(bind(server, (struct sockaddr*)&addr, sizeof(addr)))
    {
        std::cout << "error: bind" << std::endl;
    }
    
}
void Server::Start()
{
    listen(server, 5);
    client = accept(server, nullptr, nullptr);
    recv(client, buffer, sizeof(&buffer), 0);
}