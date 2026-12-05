#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "AIChatPopup.hpp"

using namespace geode::prelude;

class $modify(MyEditorUI, EditorUI) {
    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel)) return false;

        // Создаём кнопку AI
        auto aiBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("AI", "goldFont.fnt", "GJ_button_01.png", 0.8f),
            this,
            menu_selector(MyEditorUI::onAIClick)
        );

        // Позиционируем симметрично кнопке настроек (справа сверху)
        // В EditorUI кнопка настроек обычно находится в m_uiMenu или m_settingsMenu
        // Мы добавим свою кнопку в m_uiMenu (или создадим отдельное меню, если нужно)
        if (auto* menu = this->getChildByID("ui-menu"_spr)) {
            menu->addChild(aiBtn);
            aiBtn->setPosition({-30.f, 0.f}); // смещение относительно меню
        } else {
            // Если меню не найдено, создаём своё в правом верхнем углу
            auto aiMenu = CCMenu::create();
            aiMenu->addChild(aiBtn);
            aiMenu->setPosition({CCDirector::get()->getWinSize().width - 30.f, 
                                 CCDirector::get()->getWinSize().height - 30.f});
            this->addChild(aiMenu);
        }

        return true;
    }

    void onAIClick(CCObject* sender) {
        auto popup = AIChatPopup::create(m_editorLayer);
        if (popup) {
            popup->show();
        }
    }
};