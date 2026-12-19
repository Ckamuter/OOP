#include "solution.hpp"
#include <iostream>

int main() {
    Router fifo(4), priority(4, std::make_unique<PriorityQueue>());
    Router rotation(4, std::make_unique<RoundRobinQueue>());
    for (auto* router : {&fifo, &priority, &rotation}) {
        router->addPacket(2, 9, 10, 1);
        router->addPacket(2, 9, 11, 5);
        router->addPacket(1, 9, 12, 2);
    }
    for (auto* router : {&fifo, &priority, &rotation}) {
        std::cout << "Arrival times in delivery order:";
        while (true) {
            auto packet = router->forwardPacket();
            if (packet.empty()) break;
            std::cout << ' ' << packet[2];
        }
        std::cout << '\n';
    }
}
