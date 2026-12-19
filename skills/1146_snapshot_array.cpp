#include <algorithm>
#include <iterator>
#include <utility>
#include <vector>

class SnapshotArray {
    using Change = std::pair<int, int>; // версия, значение
    std::vector<std::vector<Change>> history;
    int version = 0;
public:
    explicit SnapshotArray(int length) : history(length) {}

    void set(int index, int val) {
        auto& changes = history[index];
        if (!changes.empty() && changes.back().first == version)
            changes.back().second = val;
        else
            changes.emplace_back(version, val);
    }

    int snap() { return version++; }

    int get(int index, int snap_id) const {
        const auto& changes = history[index];
        auto after = std::upper_bound(changes.begin(), changes.end(), snap_id,
            [](int id, const Change& entry) { return id < entry.first; });
        return after == changes.begin() ? 0 : std::prev(after)->second;
    }
};

#ifdef LOCAL_TESTS
#include "../tests/check.hpp"
int main() {
    SnapshotArray a(3);
    CHECK(a.snap() == 0);
    a.set(1, 7);
    a.set(1, 8);
    CHECK(a.snap() == 1);
    CHECK(a.snap() == 2);
    a.set(1, 0);
    a.set(0, 5);
    CHECK(a.snap() == 3);
    CHECK(a.get(1, 0) == 0);
    CHECK(a.get(1, 1) == 8);
    CHECK(a.get(1, 2) == 8);
    CHECK(a.get(1, 3) == 0);
    CHECK(a.get(0, 2) == 0 && a.get(0, 3) == 5);
    CHECK(a.get(2, 3) == 0);
}
#endif
