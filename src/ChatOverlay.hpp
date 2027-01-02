#pragma once
#include <Geode/Geode.hpp>
#include <deque>
#include <string>
#include <vector>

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
        auto width = static_cast<size_t>(Mod::get()->getSettingValue<int64_t>("max-chars"));
        if (width < 10) width = 10;

        for (auto& line : wrap(user + ": " + text, width)) {
            m_lines.push_back(line);
        }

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

    static std::vector<std::string> wrap(std::string const& text, size_t width) {
        std::vector<std::string> out;
        size_t pos = 0;

        while (pos < text.size()) {
            if (text.size() - pos <= width) {
                out.push_back(text.substr(pos));
                break;
            }

            size_t take = width;
            bool atSpace = text[pos + take - 1] == ' ' || text[pos + take] == ' ';
            if (!atSpace) {
                take = width - 1;
                atSpace = text[pos + take - 1] == ' ' || text[pos + take] == ' ';
            }

            while (take > 1 && pos + take < text.size() &&
                   (static_cast<unsigned char>(text[pos + take]) & 0xC0) == 0x80) {
                take--;
            }

            auto chunk = text.substr(pos, take);
            pos += take;

            if (atSpace) {
                while (!chunk.empty() && chunk.back() == ' ') chunk.pop_back();
                while (pos < text.size() && text[pos] == ' ') pos++;
            } else {
                chunk += "-";
            }

            if (!chunk.empty()) out.push_back(chunk);
        }

        return out;
    }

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
