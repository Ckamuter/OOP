#include "solution.hpp"
#include "check.hpp"

#include <random>
int main() {
    Router r(2);
    CHECK(r.forwardPacket().empty());
    CHECK(r.addPacket(1,5,10) && r.addPacket(2,5,10));
    CHECK(!r.addPacket(1,5,10));
    CHECK(r.getCount(5,10,10) == 2);
    CHECK(r.addPacket(3,8,11));
    CHECK(r.getCount(5,10,10) == 1);
    CHECK(r.forwardPacket() == std::vector<int>({2,5,10}));
    CHECK(r.statistics().accepted == 3 && r.statistics().duplicates == 1);
    Router p(4, std::make_unique<PriorityQueue>());
    p.addPacket(1,1,1,0);
    p.addPacket(2,1,2,7);
    p.addPacket(3,1,3,7);
    CHECK(p.forwardPacket()[0] == 2);
    CHECK(p.getCount(1,2,2) == 0 && p.getCount(1,1,3) == 2);
    Router rr(4, std::make_unique<RoundRobinQueue>());
    rr.addPacket(2,1,1);
    rr.addPacket(1,1,2);
    rr.addPacket(1,1,3);
    CHECK(rr.forwardPacket()[2] == 2);
    CHECK(rr.forwardPacket()[2] == 1);
    CHECK(rr.forwardPacket()[2] == 3);

    // Сравнение FIFO с прямым просмотром маленькой очереди.
    std::mt19937 rng(3508);
    Router actual(10);
    std::deque<std::vector<int>> model;
    for (int i = 0; i < 3000; ++i) {
        int now = 1 + i / 5;
        int target = 1 + static_cast<int>(rng() % 3);
        if (rng() % 4 == 0) {
            auto got = actual.forwardPacket();
            if (model.empty()) CHECK(got.empty());
            else { CHECK(got == model.front()); model.pop_front(); }
        } else {
            int from = 1 + static_cast<int>(rng() % 3);
            std::vector<int> item{from, target, now};
            bool fresh = std::find(model.begin(), model.end(), item) == model.end();
            CHECK(actual.addPacket(from,target,now) == fresh);
            if (fresh) {
                if (model.size() == 10) model.pop_front();
                model.push_back(item);
            }
        }
        int expected = 0;
        for (const auto& item : model)
            if (item[1] == target && item[2] >= now-1) ++expected;
        CHECK(actual.getCount(target,now-1,now) == expected);
    }
}
