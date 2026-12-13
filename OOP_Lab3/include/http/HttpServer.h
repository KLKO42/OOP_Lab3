#pragma once
#include "http/Router.h"
#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <thread>

class HttpServer {
private:
    boost::asio::io_context& ioc_;
    boost::asio::ip::tcp::acceptor acceptor_;
    Router router_;

    void doAccept();
    void handleSession(boost::asio::ip::tcp::socket socket);

public:
    HttpServer(boost::asio::io_context& ioc, short port, DeliveryService& service);
    void start();
};