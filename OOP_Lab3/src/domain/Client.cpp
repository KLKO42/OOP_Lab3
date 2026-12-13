#include "domain/Client.h"
#include <stdexcept>

Client::Client(int id, std::string firstName, std::string lastName)
    : id(id), firstName(std::move(firstName)), lastName(std::move(lastName)) {
}

boost::json::object Client::toJson() const {
    boost::json::object obj;
    obj["id"] = id;
    obj["firstName"] = firstName;
    obj["lastName"] = lastName;
    return obj;
}

Client Client::fromJson(const boost::json::object& obj) {
    Client c;
    c.id = obj.at("id").as_int64();
    c.firstName = obj.at("firstName").as_string().c_str();
    c.lastName = obj.at("lastName").as_string().c_str();
    return c;
}