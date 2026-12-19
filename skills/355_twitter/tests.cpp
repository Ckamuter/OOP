#include "solution.hpp"
#include "check.hpp"

int main() {
    Twitter app;
    CHECK(app.getNewsFeed(1).empty());
    auto box = std::make_shared<Inbox>();
    app.subscribe(box);
    app.postTweet(1, 50);
    app.follow(1, 1);
    app.follow(1, 2);
    app.follow(1, 2);
    CHECK(box->messages.size() == 1 && box->messages.front().first == 2);
    CHECK(app.publish(2, 8, std::make_unique<ImagePost>("photo")));
    CHECK(!app.publish(2, 8, std::make_unique<ImagePost>("duplicate")));
    app.publish(1, 4, std::make_unique<VideoPost>("film"));
    CHECK(app.render(4) == "[video] film" && app.render(8) == "[image] photo");
    app.like(8);
    CHECK(box->messages.back().second == "Like on 8");
    CHECK(app.getNewsFeed(1) == std::vector<int>({4, 8, 50}));
    app.unfollow(1, 2);
    CHECK(app.getNewsFeed(1) == std::vector<int>({4, 50}));
    box.reset();
    app.follow(1, 2);
    for (int i = 0; i < 30; ++i) app.postTweet(1 + i % 3, 100 + i);
    CHECK(app.getNewsFeed(1) == std::vector<int>({128,127,125,124,122,121,119,118,116,115}));
}
