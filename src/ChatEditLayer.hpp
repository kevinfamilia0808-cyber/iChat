#pragma once
#include <Geode/Geode.hpp>
#include <map>
#include "ChatOverlay.hpp"

using namespace geode::prelude;

class ChatEditLayer : public CCLayerColor {
public:
    static ChatEditLayer* create(CCNode* pauseLayer);

    void registerWithTouchDispatcher() override;
    bool ccTouchBegan(CCTouch* touch, CCEvent* event) override;
    void ccTouchMoved(CCTouch* touch, CCEvent* event) override;
    void ccTouchEnded(CCTouch* touch, CCEvent* event) override;
    void ccTouchCancelled(CCTouch* touch, CCEvent* event) override;

private:
    bool init(CCNode* pauseLayer);
    void finish(bool save);
    int buttonAt(CCPoint const& worldPoint);

    Ref<CCNode> m_pause;
    ChatOverlay* m_preview = nullptr;
    ButtonSprite* m_confirm = nullptr;
    ButtonSprite* m_cancel = nullptr;
    std::map<int, CCPoint> m_touches;
    int m_buttonTouch = -1;
    int m_buttonKind = 0;
};
