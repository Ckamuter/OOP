#include "solution.hpp"
#include <iostream>

int main() {
    Interpreter interpreter;
    for (auto s : {"(add -1 4)", "(let x 2 (add (let x 7 (mult x 3)) x))",
                   "(let x 2 y (add x 1) (mult y x))"})
        std::cout << s << " = " << interpreter.evaluate(s) << '\n';
}
