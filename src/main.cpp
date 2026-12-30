#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <deque>
#include "YouTubeChat.hpp"

using namespace geode::prelude;

class ChatOverlay : public CCNode {
public:
    static ChatOverlay* create() {
        auto ret = new ChatOverlay();
        if (ret->init()) { ret->autorelease(); return ret; }
        delete ret;
        return nullptr;
    }

    void addMessage(std::string const& user, std::string const& text) {
        auto line = user + ": " + text;
        if (line.size() > 70) line = line.substr(0, 67) + "...";
        m_lines.push_back(line);
        auto max = static_cast<size_t>(Mod::get()->getSettingValue<int64_t>("max-lines"));
        while (m_lines.size() > max) m_lines.pop_front();
        refresh();
    }

private:
    std::deque<std::string> m_lines;
    CCLabelBMFont* m_label = nullptr;

    bool init() {
        if (!CCNode::init()) return false;
        m_label = CCLabelBMFont::create("", "chatFont.fnt");
        if (!m_label) return false;
        m_label->setID("chat-label"_spr);
        m_label->setAnchorPoint({0.f, 0.f});
        m_label->setAlignment(kCCTextAlignmentLeft);
        this->addChild(m_label);
        return true;
    }

    void refresh() {
        if (!m_label) return;
        std::string all;
        for (auto const& l : m_lines) all += l + "\n";
        m_label->setString(all.c_str());
        m_label->setScale(static_cast<float>(Mod::get()->getSettingValue<double>("font-scale")));
        m_label->setOpacity(static_cast<GLubyte>(Mod::get()->getSettingValue<int64_t>("opacity")));
    }
};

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
        overlay->setPosition({8.f, 8.f});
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
