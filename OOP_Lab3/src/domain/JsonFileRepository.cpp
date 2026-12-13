#include "domain/JsonFileRepository.h"
#include <fstream>
#include <boost/json.hpp>
#include <iostream>

JsonFileRepository::JsonFileRepository(const std::string& filepath) : filepath_(filepath) {
    load();
}

void JsonFileRepository::load() {
    std::ifstream file(filepath_);
    if (!file.is_open()) return;

    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    if (content.empty()) return;

    try {
        boost::json::value val = boost::json::parse(content);
        auto root = val.as_object();

        for (const auto& item : root.at("clients").as_array()) {
            Client c = Client::fromJson(item.as_object());
            addClient(c);
        }
        for (const auto& item : root.at("parcels").as_array()) {
            Parcel p = Parcel::fromJson(item.as_object());
            addParcel(p);
        }
        for (const auto& item : root.at("orders").as_array()) {
            Order o = Order::fromJson(item.as_object());
            addOrder(o);
        }
    }
    catch (const std::exception& e) {
        std::cerr << "[REPO ERROR] Ошибка загрузки JSON: " << e.what() << "\n";
    }
}

void JsonFileRepository::save() {
    boost::json::object root;

    boost::json::array clientsArr;
    for (const auto& c : getAllClients()) clientsArr.push_back(c.toJson());
    root["clients"] = clientsArr;

    boost::json::array parcelsArr;
    for (const auto& p : getAllParcels()) parcelsArr.push_back(p.toJson());
    root["parcels"] = parcelsArr;

    boost::json::array ordersArr;
    for (const auto& o : getAllOrders()) ordersArr.push_back(o.toJson());
    root["orders"] = ordersArr;

    std::ofstream file(filepath_, std::ios::binary);
    if (file.is_open()) {
        file << boost::json::serialize(root);
    }
}