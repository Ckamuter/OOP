#include "solution.hpp"
#include "check.hpp"

int main() {
    Solution s;
    CHECK(s.evaluate("42") == 42);
    CHECK(s.evaluate("(mult -2 (add 4 -1))") == -6);
    CHECK(s.evaluate("(let x 2 (add (let x 7 (mult x 3)) x))") == 23);
    CHECK(s.evaluate("(let x 2 y (add x 1) (mult y x))") == 6);
    CHECK(s.evaluate("(let a1 2 a1 (add a1 1) a1)") == 3);
    CHECK(s.evaluate("(let x 4 (let y 3 (add x y)))") == 7);
    CHECK(s.evaluate("(let x 1 -3)") == -3);
    for (auto bad : {"x", "(add 1)", "(wrong 1 2)", "2 4", "(let a 5)", "(add 3 2", "7x"}) {
        bool rejected = false;
        try { s.evaluate(bad); } catch (const std::invalid_argument&) { rejected = true; }
        CHECK(rejected);
    }
    bool overflow = false;
    try { s.evaluate("(mult 100000 100000)"); }
    catch (const std::overflow_error&) { overflow = true; }
    CHECK(overflow);
    auto tree = Parser("(add x 5)").parse();
    Environment env;
    env.define("x",3);
    CHECK(tree->evaluate(env) == 8);
    env.define("x",7);
    CHECK(tree->evaluate(env) == 12);
}
