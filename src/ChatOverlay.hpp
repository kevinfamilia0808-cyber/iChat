#pragma once
#include <Geode/Geode.hpp>
#include <deque>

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

    void applySaved() {
        auto x = Mod::get()->getSavedValue<float>("overlay-x", 8.f);
        auto y = Mod::get()->getSavedValue<float>("overlay-y", 8.f);
        this->setPosition({x, y});
        m_scale = static_cast<float>(Mod::get()->getSettingValue<double>("font-scale"));
        refresh();
    }

    void setFontScale(float scale) {
        m_scale = scale;
        refresh();
    }

    float fontScale() const {
        return m_scale;
    }

private:
    std::deque<std::string> m_lines;
    CCLabelBMFont* m_label = nullptr;
    float m_scale = 0.35f;

    bool init() {
        if (!CCNode::init()) return false;
        m_label = CCLabelBMFont::create("", "chatFont.fnt");
        if (!m_label) return false;
        m_label->setID("chat-label"_spr);
        m_label->setAnchorPoint({0.f, 0.f});
        m_label->setAlignment(kCCTextAlignmentLeft);
        this->addChild(m_label);
        m_scale = static_cast<float>(Mod::get()->getSettingValue<double>("font-scale"));
        return true;
    }

    void refresh() {
        if (!m_label) return;
        std::string all;
        for (auto const& l : m_lines) all += l + "\n";
        m_label->setString(all.c_str());
        m_label->setScale(m_scale);
        m_label->setOpacity(static_cast<GLubyte>(Mod::get()->getSettingValue<int64_t>("opacity")));
    }
};
