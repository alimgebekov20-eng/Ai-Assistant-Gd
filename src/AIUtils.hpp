#pragma once

#include <Geode/Geode.hpp>
#include <matjson.hpp>

using namespace geode::prelude;

namespace ai_utils {
    // Преобразование позиции объекта в читаемый формат
    std::string formatPosition(const CCPoint& pos);
    
    // Парсинг координат из строки "x-y" или "x,y"
    std::optional<CCPoint> parsePosition(const std::string& str);

    // Преобразование matjson::Value в строку с отступами
    std::string prettyJson(const matjson::Value& value);

    // Безопасное получение строки из JSON
    std::string getString(const matjson::Value& obj, const std::string& key, const std::string& def = "");
    
    // Безопасное получение числа из JSON
    float getFloat(const matjson::Value& obj, const std::string& key, float def = 0.f);
    
    // Безопасное получение bool из JSON
    bool getBool(const matjson::Value& obj, const std::string& key, bool def = false);
}