#include "http/HttpServer.h"
#include "common/Logger.h"
#include <iostream>

namespace net = boost::asio;
namespace beast = boost::beast;
namespace http = beast::http;
using tcp = net::ip::tcp;

HttpServer::HttpServer(net::io_context& ioc, short port, DeliveryService& service)
    : ioc_(ioc), acceptor_(ioc, tcp::endpoint(tcp::v4(), port)), router_(service) {
}

void HttpServer::start() {
    Logger::instance().log("[SERVER] Слушаем порт " + std::to_string(acceptor_.local_endpoint().port()));
    doAccept();
}

void HttpServer::doAccept() {
    acceptor_.async_accept(
        [this](beast::error_code ec, tcp::socket socket) {
            if (!ec) {
                std::thread([this, s = std::move(socket)]() mutable {
                    handleSession(std::move(s));
                    }).detach();
            }
            doAccept();
        });
}

void HttpServer::handleSession(tcp::socket socket) {
    beast::error_code ec;
    beast::flat_buffer buffer;

    while (true) {
        http::request<http::string_body> req;
        http::read(socket, buffer, req, ec);
        if (ec == http::error::end_of_stream || ec == net::error::eof) break;
        if (ec) return;

        auto res = router_.handle(req);

        http::write(socket, res, ec);
        if (ec) break;
    }

    socket.shutdown(tcp::socket::shutdown_send, ec);
}