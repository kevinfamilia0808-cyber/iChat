#include "ChatEditLayer.hpp"
#include <algorithm>

ChatEditLayer* ChatEditLayer::create(CCNode* pauseLayer) {
    auto ret = new ChatEditLayer();
    if (ret->init(pauseLayer)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool ChatEditLayer::init(CCNode* pauseLayer) {
    if (!CCLayerColor::initWithColor({0, 0, 0, 110})) return false;
    m_pause = pauseLayer;
    this->setID("chat-edit-layer"_spr);
    this->setTouchEnabled(true);

    auto winSize = CCDirector::sharedDirector()->getWinSize();

    auto title = CCLabelBMFont::create("Drag to move, pinch to resize", "bigFont.fnt");
    title->setScale(0.5f);
    title->setPosition({winSize.width / 2.f, winSize.height - 25.f});
    this->addChild(title);

    m_preview = ChatOverlay::create();
    if (!m_preview) return false;
    m_preview->setID("chat-preview"_spr);
    m_preview->applySaved();
    m_preview->addMessage("Viewer1", "This is what your chat looks like");
    m_preview->addMessage("Viewer2", "Drag me anywhere on the screen");
    m_preview->addMessage("Viewer3", "Pinch with two fingers to resize");
    this->addChild(m_preview);

    m_confirm = ButtonSprite::create("Confirm");
    m_confirm->setPosition({winSize.width / 2.f + 70.f, 30.f});
    this->addChild(m_confirm);

    m_cancel = ButtonSprite::create("Cancel");
    m_cancel->setPosition({winSize.width / 2.f - 70.f, 30.f});
    this->addChild(m_cancel);

    return true;
}

void ChatEditLayer::registerWithTouchDispatcher() {
    CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -1000, true);
}

int ChatEditLayer::buttonAt(CCPoint const& worldPoint) {
    auto local = this->convertToNodeSpace(worldPoint);
    if (m_confirm && m_confirm->boundingBox().containsPoint(local)) return 1;
    if (m_cancel && m_cancel->boundingBox().containsPoint(local)) return 2;
    return 0;
}

bool ChatEditLayer::ccTouchBegan(CCTouch* touch, CCEvent*) {
    auto id = touch->getID();
    auto loc = touch->getLocation();
    auto kind = buttonAt(loc);
    if (kind != 0 && m_buttonTouch == -1) {
        m_buttonTouch = id;
        m_buttonKind = kind;
        return true;
    }
    m_touches[id] = loc;
    return true;
}

void ChatEditLayer::ccTouchMoved(CCTouch* touch, CCEvent*) {
    auto id = touch->getID();
    if (id == m_buttonTouch) return;
    auto found = m_touches.find(id);
    if (found == m_touches.end()) return;

    auto cur = touch->getLocation();
    auto winSize = CCDirector::sharedDirector()->getWinSize();

    if (m_touches.size() == 1) {
        auto prev = found->second;
        auto pos = m_preview->getPosition() + (cur - prev);
        pos.x = std::clamp(pos.x, 0.f, winSize.width - 20.f);
        pos.y = std::clamp(pos.y, 0.f, winSize.height - 20.f);
        m_preview->setPosition(pos);
        found->second = cur;
        return;
    }

    auto first = m_touches.begin();
    auto second = std::next(first);
    auto oldDist = ccpDistance(first->second, second->second);
    found->second = cur;
    auto newDist = ccpDistance(first->second, second->second);
    if (oldDist < 1.f) return;

    auto scale = m_preview->fontScale() * (newDist / oldDist);
    scale = std::clamp(scale, 0.15f, 0.8f);
    m_preview->setFontScale(scale);
}

void ChatEditLayer::ccTouchEnded(CCTouch* touch, CCEvent*) {
    auto id = touch->getID();
    if (id == m_buttonTouch) {
        auto kind = m_buttonKind;
        m_buttonTouch = -1;
        m_buttonKind = 0;
        if (buttonAt(touch->getLocation()) == kind) {
            this->finish(kind == 1);
        }
        return;
    }
    m_touches.erase(id);
}

void ChatEditLayer::ccTouchCancelled(CCTouch* touch, CCEvent*) {
    auto id = touch->getID();
    if (id == m_buttonTouch) {
        m_buttonTouch = -1;
        m_buttonKind = 0;
        return;
    }
    m_touches.erase(id);
}

void ChatEditLayer::finish(bool save) {
    Ref<ChatEditLayer> keep = this;

    if (save && m_preview) {
        Mod::get()->setSavedValue<float>("overlay-x", m_preview->getPositionX());
        Mod::get()->setSavedValue<float>("overlay-y", m_preview->getPositionY());
        Mod::get()->setSettingValue<double>("font-scale", static_cast<double>(m_preview->fontScale()));
    }

    if (auto pl = PlayLayer::get()) {
        if (pl->m_uiLayer) {
            if (auto node = pl->m_uiLayer->getChildByID("chat-overlay"_spr)) {
                node->setVisible(true);
                if (save) static_cast<ChatOverlay*>(node)->applySaved();
            }
        }
    }

    if (m_pause) m_pause->setVisible(true);
    this->removeFromParentAndCleanup(true);
}
