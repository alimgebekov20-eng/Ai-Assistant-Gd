#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/utils/web.hpp>
#include "AICommandHandler.hpp"

class AIChatPopup : public Popup {
protected:
    CCTextInputNode* m_inputField = nullptr;
    CCLabelBMFont* m_statusLabel = nullptr;
    CCMenu* m_buttonMenu = nullptr;
    LevelEditorLayer* m_editor = nullptr;
    AICommandHandler* m_handler = nullptr;
    async::TaskHolder<web::WebResponse> m_webListener;

    bool init(LevelEditorLayer* editor);
    void onSend(CCObject* sender);
    void onSettings(CCObject* sender);
    void onClose(CCObject* sender) override;

    void sendToAI(const std::string& prompt);
    void handleAIResponse(const std::string& response);
    void updateStatus(const std::string& text);

public:
    static AIChatPopup* create(LevelEditorLayer* editor);
};