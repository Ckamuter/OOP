#include "solution.hpp"
#include <iostream>

int main() {
    UndergroundSystem metro;
    metro.checkIn(1, "A", 2);
    metro.checkIn(2, "A", 3);
    metro.checkOut(1, "B", 12);
    metro.checkOut(2, "B", 16);
    std::cout << "A -> B average: " << metro.getAverageTime("A","B") << '\n';
    StandardTariff standard;
    StudentTariff student;
    UnlimitedTariff pass;
    const ITariff* options[] = {&standard, &student, &pass};
    std::cout << "Last trip (standard, student, pass):";
    for (auto tariff : options) std::cout << ' ' << metro.lastFare(*tariff);
    std::cout << '\n';
}
