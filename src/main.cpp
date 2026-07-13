#include <net_common.hpp>
#include <client.hpp>
#include <server.hpp>

bool isExit = false;

std::vector<char> vBuffer(64);

int main()
{
    Client c;
    Server s;
    s.Connect();
    return 0;
}