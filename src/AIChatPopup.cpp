// AIChatPopup.cpp
#include "AIChatPopup.hpp"
#include <Geode/utils/web.hpp>
#include <matjson.hpp>

AIChatPopup* AIChatPopup::create(LevelEditorLayer* editor) {
    auto ret = new AIChatPopup();
    if (ret && ret->init(editor)) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool AIChatPopup::init(LevelEditorLayer* editor) {
    if (!Popup::init(420.f, 320.f)) return false;
    m_editor = editor;
    m_handler = new AICommandHandler(editor);

    this->setTitle("AI Editor Assistant");

    m_inputField = CCTextInputNode::create(300.f, 40.f, "Введите запрос...", "bigFont.fnt");
    m_inputField->setPosition({210.f, 60.f});
    this->addChild(m_inputField);

    auto sendBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Send", "goldFont.fnt", "GJ_button_01.png", 0.8f),
        this,
        menu_selector(AIChatPopup::onSend)
    );
    sendBtn->setPosition({370.f, 30.f});

    auto settingsBtn = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png"),
        this,
        menu_selector(AIChatPopup::onSettings)
    );
    settingsBtn->setPosition({20.f, 20.f});
    settingsBtn->setScale(0.6f);

    m_buttonMenu = CCMenu::create();
    m_buttonMenu->addChild(sendBtn);
    m_buttonMenu->addChild(settingsBtn);
    m_buttonMenu->setPosition({0, 0});
    this->addChild(m_buttonMenu);

    m_statusLabel = CCLabelBMFont::create("Готов к работе", "bigFont.fnt");
    m_statusLabel->setPosition({210.f, 10.f});
    m_statusLabel->setScale(0.5f);
    this->addChild(m_statusLabel);

    return true;
}

void AIChatPopup::onSend(CCObject* sender) {
    std::string prompt = m_inputField->getString();
    if (prompt.empty()) return;
    updateStatus("Отправка запроса...");
    sendToAI(prompt);
}

void AIChatPopup::sendToAI(const std::string& prompt) {
    auto* mod = Mod::get();
    std::string apiUrl = mod->getSettingValue<std::string>("api-url");
    std::string apiKey = mod->getSettingValue<std::string>("api-key");
    std::string model = mod->getSettingValue<std::string>("model");

    if (apiKey.empty()) {
        updateStatus("Ошибка: API Key не задан в настройках мода.");
        return;
    }

    matjson::Value body = matjson::Value::object();
    body["model"] = model;
    
    matjson::Value messages = matjson::Value::array();
    
    // Системный промпт
    matjson::Value sysMsg = matjson::Value::object();
    sysMsg["role"] = "system";
    sysMsg["content"] = 
        "Ты — AI-ассистент в редакторе Geometry Dash. Ты можешь выполнять команды над объектами, "
        "отправляя JSON. Доступные действия: get_objects, get_object_details, move_object, delete_object, "
        "add_object, get_groups, set_property, highlight_object. "
        "Всегда отвечай JSON-объектом с полем 'action' и другими параметрами. "
        "Например: {\"action\": \"move_object\", \"id\": 123, \"x\": 100, \"y\": 200}.";
    
    // Используем push() вместо insert(), так как в matjson Value нет insert
    messages.push(sysMsg);

    matjson::Value userMsg = matjson::Value::object();
    userMsg["role"] = "user";
    userMsg["content"] = prompt;
    messages.push(userMsg);

    body["messages"] = messages;

    auto req = web::WebRequest();
    req.header("Authorization", "Bearer " + apiKey);
    req.header("Content-Type", "application/json");
    req.bodyJSON(body);
    req.timeout(std::chrono::seconds(30));

    m_webListener.spawn(
        "AI Request",
        req.post(apiUrl + "/chat/completions"),
        [this](web::WebResponse res) {
            if (!res.ok()) {
                updateStatus("Ошибка API: " + std::to_string(res.code()));
                return;
            }
            auto jsonRes = res.json();
            if (!jsonRes) {
                updateStatus("Ошибка: неверный JSON от API");
                return;
            }
            auto root = jsonRes.unwrap();
            
            // Результат get() нужно разворачивать через .unwrap()
            auto choicesRes = root.get("choices");
            if (choicesRes.isErr()) {
                updateStatus("Ошибка: нет поля choices");
                return;
            }
            auto& choices = choicesRes.unwrap();
            
            if (!choices.isArray() || choices.size() == 0) {
                updateStatus("Ошибка: пустой ответ");
                return;
            }
            
            auto first = choices[0];
            if (!first.isObject()) {
                updateStatus("Ошибка: неверный формат choice");
                return;
            }
            
            auto messageRes = first.get("message");
            if (messageRes.isErr() || !messageRes.unwrap().isObject()) {
                updateStatus("Ошибка: нет message");
                return;
            }
            
            std::string content = ai_utils::getString(messageRes.unwrap(), "content");
            handleAIResponse(content);
        }
    );
}

void AIChatPopup::handleAIResponse(const std::string& response) {
    auto parseRes = matjson::parse(response);
    if (parseRes) {
        std::string result = m_handler->processCommand(response);
        updateStatus("Результат: " + result.substr(0, 80) + "...");
        log::info("AI Command Result: {}", result);
    } else {
        updateStatus("Ответ: " + response.substr(0, 80) + "...");
    }
}

void AIChatPopup::updateStatus(const std::string& text) {
    if (m_statusLabel) {
        m_statusLabel->setString(text.c_str());
    }
}

void AIChatPopup::onSettings(CCObject* sender) {
    geode::openSettingsPopup(Mod::get());
}

void AIChatPopup::onClose(CCObject* sender) {
    Popup::onClose(sender);
}
