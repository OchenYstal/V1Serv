#pragma once

#include "ClientService.hpp"
#include "Protocol.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <iostream>

class Server
{
    private:
    char buffer[1024];
    sockaddr_in addr;
    int server;
    int client;
    ResponseParser parse;
    CLService clientService;
    

    public:
    Server();
    Response SendCommand(const std::string& cmd);
    void Start();
};
