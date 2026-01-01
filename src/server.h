
#include <netinet/in.h>

class Server
{
private:
    int Port;
    int MaxConnections;
    sockaddr_in addr;

public:
    Server(int port, int maxConnections);
    ~Server();

    void Start();

private:
    int CreateSocket();
    int BindSocket(int server_fd);
    int ListenSocket(int server_fd);
    void StartAccept(int server_fd);
};