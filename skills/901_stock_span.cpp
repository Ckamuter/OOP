#include <utility>
#include <vector>

class StockSpanner {
    // Пары (цена, число дней в группе). Цены строго убывают.
    std::vector<std::pair<int, int>> groups;
public:
    int next(int price) {
        int span = 1;
        while (!groups.empty() && groups.back().first <= price) {
            span += groups.back().second;
            groups.pop_back();
        }
        groups.emplace_back(price, span);
        return span;
    }
};

#ifdef LOCAL_TESTS
#include "../tests/check.hpp"
int main() {
    StockSpanner s;
    CHECK(s.next(90) == 1);
    CHECK(s.next(60) == 1);
    CHECK(s.next(60) == 2);
    CHECK(s.next(70) == 3);
    CHECK(s.next(65) == 1);
    CHECK(s.next(80) == 5);
    CHECK(s.next(90) == 7);
    StockSpanner other;
    CHECK(other.next(100) == 1);
}
#endif
