#pragma once
#include "domain/DeliveryService.h"
#include <boost/beast/http.hpp>
#include <string>

namespace beast = boost::beast;
namespace http = beast::http;

class Router {
private:
    DeliveryService& service_;

    http::response<http::string_body> makeResponse(http::status status, const std::string& body);
    http::response<http::string_body> handleException(const std::exception& e);

public:
    explicit Router(DeliveryService& service);

    http::response<http::string_body> handle(const http::request<http::string_body>& req);
};