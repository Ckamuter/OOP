#pragma once
#include <algorithm>
#include <memory>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

class Post {
protected:
    std::string content;
public:
    explicit Post(std::string text) : content(std::move(text)) {}
    virtual ~Post() = default;
    virtual std::string render() const = 0;
};

class TextPost final : public Post {
public:
    using Post::Post;
    std::string render() const override { return content; }
};

class ImagePost final : public Post {
public:
    using Post::Post;
    std::string render() const override { return "[image] " + content; }
};

class VideoPost final : public Post {
public:
    using Post::Post;
    std::string render() const override { return "[video] " + content; }
};

class Notification {
public:
    virtual ~Notification() = default;
    virtual std::string message() const = 0;
};

class SubscriptionNotification final : public Notification {
    int follower;
public:
    explicit SubscriptionNotification(int id) : follower(id) {}
    std::string message() const override { return "New follower: " + std::to_string(follower); }
};

class LikeNotification final : public Notification {
    int post;
public:
    explicit LikeNotification(int id) : post(id) {}
    std::string message() const override { return "Like on " + std::to_string(post); }
};

class Observer {
public:
    virtual ~Observer() = default;
    virtual void receive(int recipient, const Notification& event) = 0;
};

class Inbox final : public Observer {
public:
    std::vector<std::pair<int, std::string>> messages;
    void receive(int recipient, const Notification& event) override {
        messages.emplace_back(recipient, event.message());
    }
};

struct User {
    std::unordered_set<int> following;
    std::vector<int> timeline; // Индексы в журнале, от старых к новым.
};

struct Entry {
    int author, id;
    std::unique_ptr<Post> post;
};

class NewsFeed {
    struct Cursor {
        const std::vector<int>* timeline;
        std::size_t position;
        int index() const { return (*timeline)[position]; }
        bool operator<(const Cursor& other) const { return index() < other.index(); }
    };
public:
    static std::vector<int> recent(const User& reader,
                                   const std::unordered_map<int, User>& users,
                                   const std::vector<Entry>& log) {
        std::priority_queue<Cursor> queue;
        auto include = [&](const User& user) {
            if (!user.timeline.empty())
                queue.push({&user.timeline, user.timeline.size() - 1});
        };
        include(reader);
        for (int id : reader.following) include(users.at(id));
        std::vector<int> ids;
        while (!queue.empty() && ids.size() < 10) {
            auto cursor = queue.top();
            queue.pop();
            ids.push_back(log[cursor.index()].id);
            if (cursor.position > 0) {
                --cursor.position;
                queue.push(cursor);
            }
        }
        return ids;
    }
};

class Twitter {
    std::unordered_map<int, User> users;
    std::vector<Entry> log;
    std::unordered_map<int, int> byId;
    std::vector<std::weak_ptr<Observer>> listeners;

    void notify(int id, const Notification& event) {
        std::vector<std::shared_ptr<Observer>> live;
        for (const auto& w : listeners)
            if (auto p = w.lock()) live.push_back(p);
        for (const auto& p : live) p->receive(id, event);
    }
public:
    void subscribe(const std::shared_ptr<Observer>& observer) {
        listeners.emplace_back(observer);
    }
    bool publish(int author, int id, std::unique_ptr<Post> post) {
        if (!post || byId.count(id)) return false;
        int index = static_cast<int>(log.size());
        log.push_back({author, id, std::move(post)});
        byId.emplace(id, index);
        users[author].timeline.push_back(index);
        return true;
    }
    void postTweet(int userId, int tweetId) {
        publish(userId, tweetId, std::make_unique<TextPost>(std::to_string(tweetId)));
    }
    void follow(int reader, int author) {
        if (reader == author) return;
        users.try_emplace(author);
        if (users[reader].following.insert(author).second)
            notify(author, SubscriptionNotification(reader));
    }
    void unfollow(int reader, int author) {
        users[reader].following.erase(author);
    }
    std::vector<int> getNewsFeed(int reader) const {
        auto it = users.find(reader);
        if (it == users.end()) return {};
        return NewsFeed::recent(it->second, users, log);
    }
    std::string render(int id) const { return log.at(byId.at(id)).post->render(); }
    void like(int id) { notify(log.at(byId.at(id)).author, LikeNotification(id)); }
};
