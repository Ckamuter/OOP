#include <algorithm>
#include <iterator>
#include <set>
#include <stdexcept>

class BeaconLine {
    int length;
    std::set<int> stations;
    std::multiset<int> gaps;

    void eraseOne(int gap) {
        // erase(gap) удалил бы сразу все пролёты такой длины.
        gaps.erase(gaps.find(gap));
    }

public:
    explicit BeaconLine(int n) : length(n) {
        if (n < 1 || n > 1'000'000'000)
            throw std::invalid_argument("Invalid line length");
        stations = {0, n};
        gaps.insert(n);
    }

    bool install(int x) {
        if (x <= 0 || x >= length) return false;
        auto right = stations.lower_bound(x);
        if (*right == x) return false;
        const int left = *std::prev(right);
        eraseOne(*right - left);
        gaps.insert(x - left);
        gaps.insert(*right - x);
        stations.insert(right, x);
        return true;
    }

    bool remove(int x) {
        if (x <= 0 || x >= length) return false;
        auto pos = stations.find(x);
        if (pos == stations.end()) return false;
        const int left = *std::prev(pos);
        const int right = *std::next(pos);
        eraseOne(x - left);
        eraseOne(right - x);
        gaps.insert(right - left);
        stations.erase(pos);
        return true;
    }

    int requiredRange() const { return *gaps.rbegin(); }

    int rangeWithSpare() const {
        auto largest = gaps.rbegin();
        const int half = (*largest + 1) / 2;
        auto second = std::next(largest);
        return second == gaps.rend() ? half : std::max(half, *second);
    }
};

#ifdef LOCAL_TESTS
#include "../tests/check.hpp"
#include <vector>

// Эталон проходит по координатам и пробует все позиции запасного маяка.
static int scan(const std::vector<bool>& active, int extra = -1) {
    int last = 0, longest = 0;
    for (int x = 1; x < static_cast<int>(active.size()); ++x) {
        if (active[x] || x == extra) {
            longest = std::max(longest, x - last);
            last = x;
        }
    }
    return longest;
}

static void verify(const BeaconLine& line, const std::vector<bool>& active) {
    int best = scan(active);
    CHECK(line.requiredRange() == best);
    for (int x = 1; x + 1 < static_cast<int>(active.size()); ++x)
        if (!active[x]) best = std::min(best, scan(active, x));
    CHECK(line.rangeWithSpare() == best);
    CHECK(line.requiredRange() == scan(active));
}

int main() {
    BeaconLine line(15);
    CHECK(line.requiredRange() == 15 && line.rangeWithSpare() == 8);
    CHECK(line.install(6));
    CHECK(line.requiredRange() == 9 && line.rangeWithSpare() == 6);
    CHECK(line.install(12));
    CHECK(line.requiredRange() == 6 && line.rangeWithSpare() == 6);
    CHECK(!line.install(12) && !line.remove(9));
    CHECK(!line.remove(0) && !line.remove(15));
    CHECK(!line.install(-1) && !line.install(16));
    CHECK(line.remove(6));
    CHECK(line.requiredRange() == 12 && line.rangeWithSpare() == 6);
    CHECK(line.remove(12) && line.requiredRange() == 15);
    BeaconLine large(1'000'000'000);
    CHECK(large.rangeWithSpare() == 500'000'000);
    for (int n : {0, -1, 1'000'000'001}) {
        bool rejected = false;
        try { BeaconLine invalid(n); }
        catch (const std::invalid_argument&) { rejected = true; }
        CHECK(rejected);
    }

    for (int n = 1; n <= 10; ++n) {
        for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
            BeaconLine current(n);
            std::vector<bool> active(n + 1, false);
            active[0] = active[n] = true;
            for (int x = 1; x < n; ++x) {
                if (mask & (1 << (x - 1))) {
                    CHECK(current.install(x));
                    active[x] = true;
                }
            }
            verify(current, active);
            for (int x = 0; x <= n; ++x) {
                BeaconLine added = current, removed = current;
                auto expected = active;
                CHECK(added.install(x) == !active[x]);
                expected[x] = true;
                verify(added, expected);
                const bool canRemove = x > 0 && x < n && active[x];
                CHECK(removed.remove(x) == canRemove);
                expected[x] = canRemove ? false : active[x];
                verify(removed, expected);
            }
        }
    }
}
#endif
