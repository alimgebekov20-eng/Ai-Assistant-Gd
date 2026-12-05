// AIUtils.cpp
#include "AIUtils.hpp"

namespace ai_utils {
    std::string formatPosition(const CCPoint& pos) {
        return fmt::format("({:.1f}, {:.1f})", pos.x, pos.y);
    }

    std::optional<CCPoint> parsePosition(const std::string& str) {
        std::string s = str;
        std::replace(s.begin(), s.end(), ',', '-');
        auto parts = geode::utils::string::split(s, "-");
        if (parts.size() != 2) return std::nullopt;
        auto x = geode::utils::numFromString<float>(parts[0]);
        auto y = geode::utils::numFromString<float>(parts[1]);
        if (!x || !y) return std::nullopt;
        return CCPoint{x.unwrap(), y.unwrap()};
    }

    std::string prettyJson(const matjson::Value& value) {
        return value.dump(matjson::TAB_INDENTATION);
    }

    std::string getString(const matjson::Value& obj, const std::string& key, const std::string& def) {
        if (auto res = obj.get(key); res.isOk()) {
            auto& val = res.unwrap();
            if (val.isString()) {
                // asString() возвращает Result<string>, разворачиваем
                if (auto strRes = val.asString(); strRes.isOk()) {
                    return strRes.unwrap();
                }
            }
        }
        return def;
    }

    float getFloat(const matjson::Value& obj, const std::string& key, float def) {
        if (auto res = obj.get(key); res.isOk()) {
            auto& val = res.unwrap();
            if (val.isNumber()) {
                // asDouble() возвращает Result<double>, разворачиваем
                if (auto dblRes = val.asDouble(); dblRes.isOk()) {
                    return static_cast<float>(dblRes.unwrap());
                }
            }
        }
        return def;
    }

    bool getBool(const matjson::Value& obj, const std::string& key, bool def) {
        if (auto res = obj.get(key); res.isOk()) {
            auto& val = res.unwrap();
            if (val.isBool()) {
                // asBool() возвращает Result<bool>, разворачиваем
                if (auto boolRes = val.asBool(); boolRes.isOk()) {
                    return boolRes.unwrap();
                }
            }
        }
        return def;
    }
}
