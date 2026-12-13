#pragma once
#include <string>
#include <boost/json.hpp>

class Parcel {
public:
    int id = 0;
    int clientId = 0;
    double weightGrams = 0.0;
    double declaredValue = 0.0;

    Parcel() = default;
    Parcel(int id, int clientId, double weightGrams, double declaredValue);

    boost::json::object toJson() const;
    static Parcel fromJson(const boost::json::object& obj);
};