#include "Master.hpp"
#include "Protocol.hpp"
#include "Response.hpp"
#include <arpa/inet.h>
#include <sstream>
#include <unistd.h>

Server::Server()
{  
    server = socket(AF_INET, SOCK_STREAM, 0);
    if (server < 0) {
        perror("socket");
        exit(1);
    }
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9571);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    int ConnnectToMaster = connect(server, (struct sockaddr*)&addr, sizeof(addr));
    if(ConnnectToMaster == -1)
    {
        perror("connect");
        exit(1);
    }
}
void Server::Start()
{
    Response resp = SendCommand("PING\n");
    if (resp.status != ResponseStatus::Ok) {
        std::cerr << "Status Not OK: " << resp.message << std::endl;
        exit(1);
    }
    else
    {
        std::cout << "Status OK: " << resp.message << std::endl;
    }
    SendCommand("ADD_USER uuid=abc limit=10");
    SendCommand("STAT_USERS");
}
Response Server::SendCommand(const std::string& cmd) {
    std::cout << ">> " << cmd << std::endl;
    int Send = send(server, cmd.c_str(), cmd.size(), 0);
    if(Send == -1)
    {
        perror("send");
        exit(1);
    }
    char buf[2048];
    
    ssize_t n = read(server, buf, sizeof(buf));
    if (n == -1) {
        return {ResponseStatus::Error, "Worker disconnected"};
    }
    buf[n] = '\0';
    std::cout << ">> [" << buf << "]" << std::endl;
    return parse.parse(buf);
}
