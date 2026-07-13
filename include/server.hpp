#pragma once
#include <net_common.hpp>
#include <tsqueue.hpp>

class Server
{
    net::tsqueue<std::string> tsqueue{};
    asio::io_context context{};
    asio::ip::tcp::socket socket{context};

public:
    Server()
    {
    }
    void Connect()
    {
        std::cout << "connected\n";
    }
    void Close()
    {
    }
    void Listen()
    {
    }
};