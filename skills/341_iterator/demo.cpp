#include "solution.hpp"
#include <iostream>

void print(IIterator& iterator) {
    while (iterator.hasNext()) std::cout << iterator.next() << ' ';
    std::cout << '\n';
}

int main() {
    NestedCollection data({number(1), group({number(2), group({}), number(3)}), number(4)});
    auto eager = data.eager();
    auto lazy = data.lazy();
    std::cout << "Eager: ";
    print(*eager);
    std::cout << "Lazy:  ";
    print(*lazy);
}
