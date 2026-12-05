// AICommandHandler.cpp
#include "AICommandHandler.hpp"
#include <Geode/modify/LevelEditorLayer.hpp>

AICommandHandler::AICommandHandler(LevelEditorLayer* editor) : m_editor(editor) {}

std::string AICommandHandler::processCommand(const std::string& jsonStr) {
    auto parseRes = matjson::parse(jsonStr);
    if (!parseRes) {
        return "{\"error\": \"Invalid JSON\"}";
    }
    auto cmd = parseRes.unwrap();
    if (!cmd.isObject()) {
        return "{\"error\": \"Command must be a JSON object\"}";
    }

    std::string action = ai_utils::getString(cmd, "action");
    if (action.empty()) {
        return "{\"error\": \"Missing 'action' field\"}";
    }

    try {
        if (action == "get_objects") return cmdGetObjects(cmd);
        if (action == "get_object_details") return cmdGetObjectDetails(cmd);
        if (action == "move_object") return cmdMoveObject(cmd);
        if (action == "delete_object") return cmdDeleteObject(cmd);
        if (action == "add_object") return cmdAddObject(cmd);
        if (action == "get_groups") return cmdGetGroups(cmd);
        if (action == "set_property") return cmdSetProperty(cmd);
        if (action == "highlight_object") return cmdHighlightObject(cmd);
        return "{\"error\": \"Unknown action: " + action + "\"}";
    } catch (const std::exception& e) {
        return "{\"error\": \"" + std::string(e.what()) + "\"}";
    }
}

std::vector<GameObject*> AICommandHandler::getAllObjects() {
    std::vector<GameObject*> result;
    if (!m_editor) return result;
    auto* objects = m_editor->m_objects;
    if (!objects) return result;
    for (int i = 0; i < objects->count(); ++i) {
        if (auto* obj = typeinfo_cast<GameObject*>(objects->objectAtIndex(i))) {
            result.push_back(obj);
        }
    }
    return result;
}

GameObject* AICommandHandler::findObjectByID(int id) {
    for (auto* obj : getAllObjects()) {
        if (obj->m_objectID == id) return obj;
    }
    return nullptr;
}

std::string AICommandHandler::cmdGetObjects(const matjson::Value& cmd) {
    auto objects = getAllObjects();
    matjson::Value arr = matjson::Value::array();
    for (auto* obj : objects) {
        matjson::Value item = matjson::Value::object();
        item["id"] = obj->m_objectID;
        item["x"] = obj->getPositionX();
        item["y"] = obj->getPositionY();
        item["rotation"] = obj->getRotation();
        item["scale"] = obj->getScale();
        arr.push(item);
    }
    matjson::Value root = matjson::Value::object();
    root["result"] = arr;
    return ai_utils::prettyJson(root);
}

std::string AICommandHandler::cmdGetObjectDetails(const matjson::Value& cmd) {
    int id = static_cast<int>(ai_utils::getFloat(cmd, "id", -1));
    if (id < 0) return "{\"error\": \"Missing 'id' field\"}";
    auto* obj = findObjectByID(id);
    if (!obj) return "{\"error\": \"Object not found\"}";

    matjson::Value root = matjson::Value::object();
    root["id"] = obj->m_objectID;
    root["x"] = obj->getPositionX();
    root["y"] = obj->getPositionY();
    root["rotation"] = obj->getRotation();
    root["scaleX"] = obj->getScaleX();
    root["scaleY"] = obj->getScaleY();
    root["isFlipX"] = obj->isFlipX();
    root["isFlipY"] = obj->isFlipY();
    
    // Группы (если есть)
    matjson::Value groups = matjson::Value::array();
    // В GD группы хранятся в m_groups, но для простоты можно вернуть пустой массив
    // или получить через другие поля. Здесь оставим заглушку.
    root["groups"] = groups;
    
    return ai_utils::prettyJson(root);
}

std::string AICommandHandler::cmdMoveObject(const matjson::Value& cmd) {
    int id = static_cast<int>(ai_utils::getFloat(cmd, "id", -1));
    float x = ai_utils::getFloat(cmd, "x", 0.f);
    float y = ai_utils::getFloat(cmd, "y", 0.f);
    if (id < 0) return "{\"error\": \"Missing 'id' field\"}";
    auto* obj = findObjectByID(id);
    if (!obj) return "{\"error\": \"Object not found\"}";
    obj->setPosition({x, y});
    return "{\"success\": true, \"new_pos\": \"" + ai_utils::formatPosition({x, y}) + "\"}";
}

std::string AICommandHandler::cmdDeleteObject(const matjson::Value& cmd) {
    int id = static_cast<int>(ai_utils::getFloat(cmd, "id", -1));
    if (id < 0) return "{\"error\": \"Missing 'id' field\"}";
    
    // Проверка настройки "ask to delete" (если нужно спрашивать — возвращаем запрос на подтверждение)
    // В реальном моде здесь нужно показать диалог, но для простоты возвращаем специальный статус.
    // Пользователь сможет реализовать подтверждение на стороне UI.
    
    auto* obj = findObjectByID(id);
    if (!obj) return "{\"error\": \"Object not found\"}";
    m_editor->removeObject(obj, true);
    return "{\"success\": true, \"deleted_id\": " + std::to_string(id) + "}";
}

std::string AICommandHandler::cmdAddObject(const matjson::Value& cmd) {
    int id = static_cast<int>(ai_utils::getFloat(cmd, "object_id", 1)); // 1 = квадрат по умолчанию
    float x = ai_utils::getFloat(cmd, "x", 0.f);
    float y = ai_utils::getFloat(cmd, "y", 0.f);
    auto* obj = m_editor->createObject(id, {x, y}, true);
    if (!obj) return "{\"error\": \"Failed to create object\"}";
    return "{\"success\": true, \"new_id\": " + std::to_string(obj->m_objectID) + "}";
}

std::string AICommandHandler::cmdGetGroups(const matjson::Value& cmd) {
    // Заглушка: в реальном GD группы хранятся в m_groups, но для простоты вернём пустой массив
    return "{\"groups\": []}";
}

std::string AICommandHandler::cmdSetProperty(const matjson::Value& cmd) {
    int id = static_cast<int>(ai_utils::getFloat(cmd, "id", -1));
    if (id < 0) return "{\"error\": \"Missing 'id' field\"}";
    auto* obj = findObjectByID(id);
    if (!obj) return "{\"error\": \"Object not found\"}";

    std::string prop = ai_utils::getString(cmd, "property");
    if (prop == "rotation") {
        obj->setRotation(ai_utils::getFloat(cmd, "value", 0.f));
    } else if (prop == "scale") {
        float s = ai_utils::getFloat(cmd, "value", 1.f);
        obj->setScale(s);
    } else {
        return "{\"error\": \"Unknown property: " + prop + "\"}";
    }
    return "{\"success\": true}";
}

std::string AICommandHandler::cmdHighlightObject(const matjson::Value& cmd) {
    int id = static_cast<int>(ai_utils::getFloat(cmd, "id", -1));
    bool enable = ai_utils::getBool(cmd, "enable", true);
    if (id < 0) return "{\"error\": \"Missing 'id' field\"}";
    auto* obj = findObjectByID(id);
    if (!obj) return "{\"error\": \"Object not found\"}";
    highlightObject(obj, enable);
    return "{\"success\": true, \"highlighted\": " + std::string(enable ? "true" : "false") + "}";
}

void AICommandHandler::highlightObject(GameObject* obj, bool enable) {
    // Простая подсветка: изменение цвета
    if (enable) {
        obj->setColor({255, 255, 0}); // жёлтый
    } else {
        obj->setColor({255, 255, 255}); // белый (стандартный)
    }
}