#include "server.h"

#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>
#include <cstring>

Server::Server(int port, int maxConnections)
    : Port(port), MaxConnections(maxConnections)
{
    std::memset(&addr, 0, sizeof(addr));
}

Server::~Server()
{
}

void Server::Start()
{
    int socket_fd = CreateSocket();
    BindSocket(socket_fd);
    ListenSocket(socket_fd);
    StartAccept(socket_fd);
}

int Server::CreateSocket()
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0)
    {
        std::cerr << "Socket creation failed!" << std::endl;
        exit(EXIT_FAILURE);
    }

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(Port);

    return server_fd;
}

int Server::BindSocket(int server_fd)
{
    int bind_call = bind(
        server_fd,
        reinterpret_cast<sockaddr *>(&addr),
        sizeof(addr));

    if (bind_call < 0)
    {
        std::cerr << "Bind failed!" << std::endl;
        exit(EXIT_FAILURE);
    }

    return bind_call;
}

int Server::ListenSocket(int server_fd)
{
    int listen_call = listen(server_fd, MaxConnections);

    if (listen_call < 0)
    {
        std::cerr << "Listen failed!" << std::endl;
        exit(EXIT_FAILURE);
    }

    std::cout << "Server listening on port " << Port << std::endl;
    return listen_call;
}

void Server::StartAccept(int server_fd)
{
    while (true)
    {
        sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);

        int client_fd = accept(
            server_fd,
            reinterpret_cast<sockaddr *>(&client_addr),
            &client_len);

        if (client_fd < 0)
        {
            std::cerr << "Accept failed!" << std::endl;
            continue;
        }

        char buffer[4096];
        ssize_t bytes = recv(client_fd, buffer, sizeof(buffer), 0);
        buffer[bytes] = '\0';

        if (bytes > 0)
        {
            std::cout << "Received " << bytes << " bytes" << std::endl;

            std::cout << buffer << std::endl;
        }

        std::string request(buffer);
        size_t method_end = request.find(' ');
        if (method_end != std::string::npos)
        {
            std::string method = request.substr(0, method_end);
            std::cout << "HTTP Method: " << method << std::endl;
        }
        else
        {
            std::cout << "Could not parse HTTP method" << std::endl;
        }

        close(client_fd);
    }
}
