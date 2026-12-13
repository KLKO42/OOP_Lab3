#include "domain/Order.h"
#include <stdexcept>

Order::Order(int id, int parcelId, std::string deliveryAddress, double totalCost)
    : id(id), parcelId(parcelId), deliveryAddress(std::move(deliveryAddress)), totalCost(totalCost) {
}

void Order::cancel() {
    if (status == OrderStatus::Cancelled) {
        throw std::runtime_error("Заказ уже отменен");
    }
    status = OrderStatus::Cancelled;
}

boost::json::object Order::toJson() const {
    boost::json::object obj;
    obj["id"] = id;
    obj["parcelId"] = parcelId;
    obj["deliveryAddress"] = deliveryAddress;
    obj["totalCost"] = totalCost;
    obj["status"] = (status == OrderStatus::Created) ? "Created" : "Cancelled";
    return obj;
}

Order Order::fromJson(const boost::json::object& obj) {
    Order o;
    o.id = obj.at("id").as_int64();
    o.parcelId = obj.at("parcelId").as_int64();
    o.deliveryAddress = obj.at("deliveryAddress").as_string().c_str();
    o.totalCost = obj.at("totalCost").as_double();
    std::string st = obj.at("status").as_string().c_str();
    o.status = (st == "Created") ? OrderStatus::Created : OrderStatus::Cancelled;
    return o;
}