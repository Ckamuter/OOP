#include <vector>
#include <cstddef>

class MyCircularQueue {
    std::vector<int> data;
    std::size_t first = 0;
    std::size_t count = 0;

public:
    explicit MyCircularQueue(int k) : data(k) {} // k >= 1

    bool enQueue(int value) {
        if (isFull()) return false;
        data[(first + count) % data.size()] = value;
        ++count;
        return true;
    }

    bool deQueue() {
        if (isEmpty()) return false;
        first = (first + 1) % data.size();
        --count;
        return true;
    }

    int Front() const { return isEmpty() ? -1 : data[first]; }
    int Rear() const {
        return isEmpty() ? -1 : data[(first + count - 1) % data.size()];
    }
    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == data.size(); }
};

#ifdef LOCAL_TESTS
#include "../tests/check.hpp"
int main() {
    MyCircularQueue q(2);
    CHECK(q.isEmpty() && q.Front() == -1 && q.Rear() == -1);
    CHECK(!q.deQueue());
    CHECK(q.enQueue(10) && q.enQueue(20));
    CHECK(q.isFull() && !q.enQueue(30) && q.Rear() == 20);
    CHECK(q.deQueue() && q.enQueue(30));
    CHECK(q.Front() == 20 && q.Rear() == 30);
    MyCircularQueue one(1);
    CHECK(one.enQueue(0) && one.deQueue() && one.enQueue(12));
    CHECK(one.Front() == 12 && one.Rear() == 12);
}
#endif
