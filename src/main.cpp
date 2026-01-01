#include <iostream>

#include "server.h"
int main()
{
    Server server(3001, 1000);
    server.Start();
    return 0;
}