#include "YouTubeChat.hpp"
#include <algorithm>

using namespace geode::prelude;

YouTubeChat* YouTubeChat::create(std::string apiKey, std::string videoId, MessageCallback cb) {
    auto ret = new YouTubeChat();
    if (ret->init(std::move(apiKey), std::move(videoId), std::move(cb))) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool YouTubeChat::init(std::string apiKey, std::string videoId, MessageCallback cb) {
    if (!CCNode::init()) return false;
    m_apiKey = std::move(apiKey);
    m_videoId = std::move(videoId);
    m_cb = std::move(cb);
    say("Connecting to YouTube chat...");
    this->scheduleOnce(schedule_selector(YouTubeChat::fetchChatId), 0.1f);
    return true;
}

void YouTubeChat::say(std::string const& text) {
    if (m_cb) m_cb("info", text);
}

void YouTubeChat::scheduleNextPoll(float seconds) {
    this->scheduleOnce(schedule_selector(YouTubeChat::poll), seconds);
}

void YouTubeChat::scheduleRetry(float seconds) {
    if (m_chatId.empty()) {
        this->scheduleOnce(schedule_selector(YouTubeChat::fetchChatId), seconds);
    } else {
        this->scheduleOnce(schedule_selector(YouTubeChat::poll), seconds);
    }
}

void YouTubeChat::fetchChatId(float) {
    auto url = fmt::format(
        "https://www.googleapis.com/youtube/v3/videos?part=liveStreamingDetails&id={}&key={}",
        m_videoId, m_apiKey
    );

    m_holder.spawn(
        web::WebRequest().get(url),
        [this](web::WebResponse res) {
            if (!res.ok()) {
                say(fmt::format("YouTube error {} (check API key / video ID)", res.code()));
                scheduleRetry(15.f);
                return;
            }
            auto json = res.json().unwrapOr(matjson::Value());
            auto chatId = json["items"][0]["liveStreamingDetails"]["activeLiveChatId"]
                              .asString().unwrapOr("");
            if (chatId.empty()) {
                say("No active live chat found. Is the stream live? It Being Schedule also makes it NOT work");
                scheduleRetry(15.f);
                return;
            }
            m_chatId = chatId;
            say("Connected!");
            scheduleNextPoll(0.1f);
        }
    );
}

void YouTubeChat::poll(float) {
    auto url = fmt::format(
        "https://www.googleapis.com/youtube/v3/liveChat/messages?liveChatId={}&part=snippet,authorDetails&key={}",
        m_chatId, m_apiKey
    );
    if (!m_pageToken.empty()) url += "&pageToken=" + m_pageToken;

    m_holder.spawn(
        web::WebRequest().get(url),
        [this](web::WebResponse res) {
            if (!res.ok()) {
                say(fmt::format("YouTube error {}", res.code()));
                scheduleRetry(15.f);
                return;
            }
            auto json = res.json().unwrapOr(matjson::Value());

            auto items = json["items"].asArray();
            if (items.isOk()) {
                for (auto& item : items.unwrap()) {
                    auto text = item["snippet"]["displayMessage"].asString().unwrapOr("");
                    auto user = item["authorDetails"]["displayName"].asString().unwrapOr("?");
                    if (!text.empty() && m_cb) m_cb(user, text);
                }
            }

            m_pageToken = json["nextPageToken"].asString().unwrapOr(m_pageToken);

            auto ms = json["pollingIntervalMillis"].asInt().unwrapOr(5000);
            scheduleNextPoll(std::max<float>(5.f, static_cast<float>(ms) / 1000.f));
        }
    );
}
