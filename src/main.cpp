#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include "ChatOverlay.hpp"
#include "ChatEditLayer.hpp"
#include "YouTubeChat.hpp"

using namespace geode::prelude;

class $modify(ChatPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;

        auto apiKey = Mod::get()->getSettingValue<std::string>("youtube-api-key");
        auto videoId = Mod::get()->getSettingValue<std::string>("youtube-video-id");
        if (apiKey.empty() || videoId.empty()) return true;
        if (!m_uiLayer) return true;

        auto overlay = ChatOverlay::create();
        if (!overlay) return true;
        overlay->setID("chat-overlay"_spr);
        overlay->applySaved();
        overlay->setZOrder(1000);
        m_uiLayer->addChild(overlay);

        auto chat = YouTubeChat::create(apiKey, videoId, [overlay](std::string user, std::string text) {
            overlay->addMessage(user, text);
        });
        if (!chat) return true;
        chat->setID("youtube-chat"_spr);
        overlay->addChild(chat);
        return true;
    }
};

class $modify(ChatPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto sprite = ButtonSprite::create("Chat");
        auto button = CCMenuItemSpriteExtra::create(sprite, this, menu_selector(ChatPauseLayer::onEditChat));
        button->setID("edit-chat-button"_spr);

        auto menu = CCMenu::create();
        menu->setID("edit-chat-menu"_spr);
        menu->addChild(button);
        menu->setPosition({winSize.width - 50.f, 25.f});
        this->addChild(menu);
    }

    void onEditChat(CCObject*) {
        auto scene = CCDirector::sharedDirector()->getRunningScene();
        if (!scene) return;

        auto layer = ChatEditLayer::create(this);
        if (!layer) return;

        if (auto pl = PlayLayer::get()) {
            if (pl->m_uiLayer) {
                if (auto node = pl->m_uiLayer->getChildByID("chat-overlay"_spr)) {
                    node->setVisible(false);
                }
            }
        }

        this->setVisible(false);
        scene->addChild(layer, 100000);
    }
};
