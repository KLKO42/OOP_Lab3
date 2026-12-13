#include "domain/Parcel.h"

Parcel::Parcel(int id, int clientId, double weightGrams, double declaredValue)
    : id(id), clientId(clientId), weightGrams(weightGrams), declaredValue(declaredValue) {
}

boost::json::object Parcel::toJson() const {
    boost::json::object obj;
    obj["id"] = id;
    obj["clientId"] = clientId;
    obj["weightGrams"] = weightGrams;
    obj["declaredValue"] = declaredValue;
    return obj;
}

Parcel Parcel::fromJson(const boost::json::object& obj) {
    Parcel p;
    p.id = obj.at("id").as_int64();
    p.clientId = obj.at("clientId").as_int64();
    p.weightGrams = obj.at("weightGrams").as_double();
    p.declaredValue = obj.at("declaredValue").as_double();
    return p;
}