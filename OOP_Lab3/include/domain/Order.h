#pragma once
#include <string>
#include <boost/json.hpp>

enum class OrderStatus {
    Created,  
    Cancelled 
};

class Order {
public:
    int id = 0;
    int parcelId = 0;
    std::string deliveryAddress;
    double totalCost = 0.0;
    OrderStatus status = OrderStatus::Created;

    Order() = default;
    Order(int id, int parcelId, std::string deliveryAddress, double totalCost);

    void cancel();
    bool isCancelled() const { return status == OrderStatus::Cancelled; }

    boost::json::object toJson() const;
    static Order fromJson(const boost::json::object& obj);
};