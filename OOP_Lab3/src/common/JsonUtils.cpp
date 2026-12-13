#include "common/JsonUtils.h"

namespace json_utils {

    boost::json::value getField(const boost::json::object& obj, const std::string& key) {
        auto it = obj.find(key);
        if (it == obj.end()) {
            throw std::runtime_error("Отсутствует поле: " + key);
        }
        return it->value();
    }

    std::string makeError(const std::string& msg) {
        boost::json::object obj;
        obj["error"] = msg;
        return boost::json::serialize(obj);
    }

} 