#include "http/Router.h"
#include "common/JsonUtils.h"
#include "common/Logger.h"
#include <boost/json.hpp>
#include <regex>

Router::Router(DeliveryService& service) : service_(service) {}

http::response<http::string_body> Router::makeResponse(http::status status, const std::string& body) {
    http::response<http::string_body> res{ status, 11 };
    res.set(http::field::server, "DeliveryService/1.0");
    res.set(http::field::content_type, "application/json");
    res.body() = body;
    res.prepare_payload();
    return res;
}

http::response<http::string_body> Router::handleException(const std::exception& e) {
    std::string msg = e.what();
    Logger::instance().log("[ERROR] " + msg);

    if (dynamic_cast<const NotFoundException*>(&e)) return makeResponse(http::status::not_found, json_utils::makeError(msg));
    if (dynamic_cast<const ConflictException*>(&e)) return makeResponse(http::status::conflict, json_utils::makeError(msg));
    if (dynamic_cast<const BadRequestException*>(&e)) return makeResponse(http::status::bad_request, json_utils::makeError(msg));

    return makeResponse(http::status::internal_server_error, json_utils::makeError("Внутренняя ошибка сервера"));
}

http::response<http::string_body> Router::handle(const http::request<http::string_body>& req) {
    std::string target = std::string(req.target());
    std::string method = std::string(req.method_string());

    Logger::instance().log("[HTTP] " + method + " " + target);

    try {
        auto body = req.body();
        boost::json::value jsonBody;
        if (!body.empty()) {
            jsonBody = boost::json::parse(body);
        }

        if (target == "/clients" && method == "POST") {
            auto obj = jsonBody.as_object();
            std::string first = json_utils::getField(obj, "firstName").as_string().c_str();
            std::string last = json_utils::getField(obj, "lastName").as_string().c_str();
            Client c = service_.createClient(first, last);
            return makeResponse(http::status::created, boost::json::serialize(c.toJson()));
        }
        if (target == "/clients" && method == "GET") {
            boost::json::array arr;
            for (const auto& c : service_.getAllClients()) arr.push_back(c.toJson());
            return makeResponse(http::status::ok, boost::json::serialize(arr));
        }

        std::regex clientIdRegex(R"(^/clients/(\d+)$)");
        std::smatch match;
        if (std::regex_match(target, match, clientIdRegex)) {
            int id = std::stoi(match[1]);
            if (method == "GET") {
                auto c = service_.getClient(id);
                if (!c) throw NotFoundException("Клиент не найден");
                return makeResponse(http::status::ok, boost::json::serialize(c->toJson()));
            }
            if (method == "PUT") {
                auto obj = jsonBody.as_object();
                std::string first = json_utils::getField(obj, "firstName").as_string().c_str();
                std::string last = json_utils::getField(obj, "lastName").as_string().c_str();
                Client c = service_.updateClient(id, first, last);
                return makeResponse(http::status::ok, boost::json::serialize(c.toJson()));
            }
            if (method == "DELETE") {
                service_.deleteClient(id);
                return makeResponse(http::status::ok, "{\"status\":\"deleted\"}");
            }
        }

        if (target == "/parcels" && method == "POST") {
            auto obj = jsonBody.as_object();
            int clientId = json_utils::getField(obj, "clientId").as_int64();
            double weight = json_utils::getField(obj, "weightGrams").as_double();
            double value = json_utils::getField(obj, "declaredValue").as_double();
            Parcel p = service_.createParcel(clientId, weight, value);
            return makeResponse(http::status::created, boost::json::serialize(p.toJson()));
        }
        if (target == "/parcels" && method == "GET") {
            boost::json::array arr;
            for (const auto& p : service_.getAllParcels()) arr.push_back(p.toJson());
            return makeResponse(http::status::ok, boost::json::serialize(arr));
        }

        std::regex parcelIdRegex(R"(^/parcels/(\d+)$)");
        if (std::regex_match(target, match, parcelIdRegex)) {
            int id = std::stoi(match[1]);
            if (method == "GET") {
                auto p = service_.getParcel(id);
                if (!p) throw NotFoundException("Посылка не найдена");
                return makeResponse(http::status::ok, boost::json::serialize(p->toJson()));
            }
            if (method == "PUT") {
                auto obj = jsonBody.as_object();
                double weight = json_utils::getField(obj, "weightGrams").as_double();
                double value = json_utils::getField(obj, "declaredValue").as_double();
                Parcel p = service_.updateParcel(id, weight, value);
                return makeResponse(http::status::ok, boost::json::serialize(p.toJson()));
            }
            if (method == "DELETE") {
                service_.deleteParcel(id);
                return makeResponse(http::status::ok, "{\"status\":\"deleted\"}");
            }
        }

        if (target == "/orders" && method == "POST") {
            auto obj = jsonBody.as_object();
            int parcelId = json_utils::getField(obj, "parcelId").as_int64();
            std::string addr = json_utils::getField(obj, "deliveryAddress").as_string().c_str();
            Order o = service_.createOrder(parcelId, addr);
            return makeResponse(http::status::created, boost::json::serialize(o.toJson()));
        }
        if (target == "/orders" && method == "GET") {
            boost::json::array arr;
            for (const auto& o : service_.getAllOrders()) arr.push_back(o.toJson());
            return makeResponse(http::status::ok, boost::json::serialize(arr));
        }

        std::regex orderCancelRegex(R"(^/orders/(\d+)/cancel$)");
        if (std::regex_match(target, match, orderCancelRegex) && method == "POST") {
            int id = std::stoi(match[1]);
            service_.cancelOrder(id);
            return makeResponse(http::status::ok, "{\"status\":\"cancelled\"}");
        }

        std::regex orderIdRegex(R"(^/orders/(\d+)$)");
        if (std::regex_match(target, match, orderIdRegex) && method == "GET") {
            int id = std::stoi(match[1]);
            auto o = service_.getOrder(id);
            if (!o) throw NotFoundException("Заказ не найден");
            return makeResponse(http::status::ok, boost::json::serialize(o->toJson()));
        }

        return makeResponse(http::status::not_found, json_utils::makeError("Маршрут не найден"));

    }
    catch (const std::exception& e) {
        return handleException(e);
    }
}