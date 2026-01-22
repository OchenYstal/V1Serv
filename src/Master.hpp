#pragma once

#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <iostream>

class Server
{
    private:
    sockaddr_in addr;
    int server;
    int client;
    std::string* buffer;

    public:
    Server();
    void Start();
};