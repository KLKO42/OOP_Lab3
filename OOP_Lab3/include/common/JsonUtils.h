#pragma once
#include <boost/json.hpp>
#include <string>

namespace json_utils {
    boost::json::value getField(const boost::json::object& obj, const std::string& key);
    std::string makeError(const std::string& msg);
}