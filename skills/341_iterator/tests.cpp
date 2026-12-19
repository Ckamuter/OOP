#include "solution.hpp"
#include "check.hpp"

std::vector<int> collect(IIterator& it) {
    std::vector<int> result;
    while (it.hasNext()) {
        CHECK(it.hasNext());
        result.push_back(it.next());
    }
    CHECK(!it.hasNext());
    bool rejected = false;
    try { it.next(); } catch (const std::out_of_range&) { rejected = true; }
    CHECK(rejected);
    return result;
}

int main() {
    auto part = group({number(-3), group({}), number(0)});
    NestedCollection tree({group({}), part, number(4), part});
    auto a = tree.lazy();
    auto b = tree.eager();
    const std::vector<int> expected{-3,0,4,-3,0};
    CHECK(collect(*a) == expected);
    CHECK(collect(*b) == expected);
    auto empty = NestedCollection({group({group({})})}).lazy();
    CHECK(collect(*empty).empty());
    auto independent = NestedCollection({number(10), number(20)}).lazy();
    CHECK(independent->next() == 10 && independent->next() == 20);
    Node deep = number(42);
    for (int i = 0; i < 400; ++i) deep = group({deep});
    LazyIterator nested(deep);
    CHECK(nested.next() == 42 && !nested.hasNext());
}
