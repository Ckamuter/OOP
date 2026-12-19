#include <functional>
#include <queue>
#include <vector>

class MedianFinder {
    std::priority_queue<int> lower;
    std::priority_queue<int, std::vector<int>, std::greater<int>> upper;

    void rebalance() {
        if (lower.size() > upper.size() + 1) {
            upper.push(lower.top());
            lower.pop();
        } else if (upper.size() > lower.size()) {
            lower.push(upper.top());
            upper.pop();
        }
    }

public:
    void addNum(int num) {
        if (lower.empty() || num <= lower.top()) lower.push(num);
        else upper.push(num);
        rebalance();
    }

    // По условию к этому моменту добавлено хотя бы одно число.
    double findMedian() const {
        if (lower.size() != upper.size()) return lower.top();
        return (static_cast<double>(lower.top()) + upper.top()) / 2.0;
    }
};

#ifdef LOCAL_TESTS
#include "../tests/check.hpp"
int main() {
    MedianFinder m;
    m.addNum(-5);
    CHECK(m.findMedian() == -5);
    m.addNum(2);
    CHECK(m.findMedian() == -1.5);
    m.addNum(8);
    CHECK(m.findMedian() == 2);
    m.addNum(2);
    CHECK(m.findMedian() == 2);
    m.addNum(-10);
    CHECK(m.findMedian() == 2);
    m.addNum(-6);
    CHECK(m.findMedian() == -1.5);
    m.addNum(-9);
    CHECK(m.findMedian() == -5);
}
#endif
