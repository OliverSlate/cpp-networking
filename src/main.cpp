#include <iostream>
#include <string>

#ifdef _WIN32
#define _WIN32_WINNT 0x0A00
#endif

#define ASIO_STANDALONE
#include <asio.hpp>
#include <asio/ts/buffer.hpp>
#include <asio/ts/internet.hpp>

std::vector<char> vBuffer(32 * 1024);

void GrabSomeData(asio::ip::tcp::socket &socket)
{
    socket.async_read_some(asio::buffer(vBuffer.data(), vBuffer.size()),
                           [&](std::error_code ec, std::size_t length)
                           {
                               if (!ec)
                               {
                                   std::cout << "\n\nRead " << length << " bytes\n\n";
                                   for (char &c : vBuffer)
                                       std::cout << c;
                                   GrabSomeData(socket);
                               }
                           });
}

int main()
{
    // first we need to set up all of the variables
    asio::error_code er;
    asio::io_context context;
    asio::executor_work_guard<asio::io_context::executor_type> work = asio::make_work_guard(context);
    std::thread thdContext = std::thread([&]()
                                         { context.run(); });
    asio::ip::tcp::endpoint endpoint(asio::ip::make_address("172.66.147.243", er), 80);
    asio::ip::tcp::socket socket(context);

    // then we actually connect
    socket.connect(endpoint, er);

    if (!er)
        std::cout << "connected successfully\n";
    else
        std::cout << er.message() << "\n";
    // and we only do shit if the socket is open
    if (socket.is_open())
    {
        GrabSomeData(socket);
        std::string sRequest =
            "GET /index.html HTTP1.1\r\n"
            "Host: example.com\r\n"
            "Connection: close\r\n\r\n";
        socket.write_some(asio::buffer(sRequest.data(), sRequest.size()), er);
    }
    else
        std::cout << "socket closed\n";
    return 0;
}