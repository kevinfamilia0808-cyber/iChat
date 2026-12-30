#pragma once
#include <Geode/Geode.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/utils/async.hpp>
#include <functional>
#include <string>

class YouTubeChat : public cocos2d::CCNode {
public:
    using MessageCallback = std::function<void(std::string user, std::string text)>;

    static YouTubeChat* create(std::string apiKey, std::string videoId, MessageCallback cb);

    void poll(float dt);
    void fetchChatId(float dt);

private:
    bool init(std::string apiKey, std::string videoId, MessageCallback cb);
    void say(std::string const& text);
    void scheduleNextPoll(float seconds);
    void scheduleRetry(float seconds);

    std::string m_apiKey;
    std::string m_videoId;
    std::string m_chatId;
    std::string m_pageToken;
    MessageCallback m_cb;
    geode::async::TaskHolder<geode::utils::web::WebResponse> m_holder;
};
