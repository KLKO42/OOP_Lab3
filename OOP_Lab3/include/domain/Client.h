#pragma once
#include <string>
#include <boost/json.hpp>

class Client {
public:
    int id = 0;
    std::string firstName;
    std::string lastName;

    Client() = default;
    Client(int id, std::string firstName, std::string lastName);

    boost::json::object toJson() const;
    static Client fromJson(const boost::json::object& obj);
};