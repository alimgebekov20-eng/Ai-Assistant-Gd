#pragma once

#include <Geode/Geode.hpp>
#include <matjson.hpp>
#include "AIUtils.hpp"

class AICommandHandler {
public:
    // Конструктор принимает указатель на слой редактора
    explicit AICommandHandler(LevelEditorLayer* editor);
    
    // Основной метод: принимает JSON-строку от ИИ, парсит и выполняет
    // Возвращает JSON-строку с результатом (успех/ошибка + данные)
    std::string processCommand(const std::string& jsonStr);

private:
    LevelEditorLayer* m_editor;

    // Реализация конкретных команд
    std::string cmdGetObjects(const matjson::Value& cmd);
    std::string cmdGetObjectDetails(const matjson::Value& cmd);
    std::string cmdMoveObject(const matjson::Value& cmd);
    std::string cmdDeleteObject(const matjson::Value& cmd);
    std::string cmdAddObject(const matjson::Value& cmd);
    std::string cmdGetGroups(const matjson::Value& cmd);
    std::string cmdSetProperty(const matjson::Value& cmd);
    std::string cmdHighlightObject(const matjson::Value& cmd);
    
    // Вспомогательные методы
    GameObject* findObjectByID(int id);
    std::vector<GameObject*> getAllObjects();
    void highlightObject(GameObject* obj, bool enable);
};