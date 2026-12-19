#include "solution.hpp"
#include <iostream>

int main() {
    Twitter app;
    auto inbox = std::make_shared<Inbox>();
    app.subscribe(inbox);
    app.postTweet(1, 50);
    app.follow(1, 2);
    app.publish(2, 8, std::make_unique<ImagePost>("forest.png"));
    app.publish(1, 4, std::make_unique<VideoPost>("walk.mp4"));
    app.like(8);
    for (int id : app.getNewsFeed(1))
        std::cout << id << " | " << app.render(id) << '\n';
    for (const auto& item : inbox->messages)
        std::cout << "To " << item.first << ": " << item.second << '\n';
}
