#include <map>
#include <iterator>

class MyCalendar {
    std::map<int, int> events; // начало -> конец
public:
    bool book(int startTime, int endTime) {
        auto next = events.lower_bound(startTime);
        if (next != events.end() && next->first < endTime) return false;
        if (next != events.begin() && std::prev(next)->second > startTime)
            return false;
        events.emplace_hint(next, startTime, endTime);
        return true;
    }
};

#ifdef LOCAL_TESTS
#include "../tests/check.hpp"
int main() {
    MyCalendar c;
    CHECK(c.book(10, 20));
    CHECK(!c.book(15, 25));
    CHECK(c.book(20, 25));
    CHECK(!c.book(4, 11));
    CHECK(c.book(0, 10));
    CHECK(!c.book(10, 20));
    CHECK(!c.book(1, 30));
    CHECK(c.book(25, 26));
}
#endif
