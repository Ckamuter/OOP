#include "solution.hpp"
#include "check.hpp"

int main() {
    UndergroundSystem metro;
    metro.checkIn(1,"A",2);
    metro.checkIn(2,"A",3);
    metro.checkOut(1,"B",12);
    CHECK(metro.getAverageTime("A","B") == 10);
    metro.checkOut(2,"B",16);
    CHECK(metro.getAverageTime("A","B") == 11.5);
    CHECK(metro.lastFare(StandardTariff{}) == 46);
    CHECK(metro.lastFare(StudentTariff{}) == 23);
    CHECK(metro.lastFare(UnlimitedTariff{}) == 0);
    metro.checkIn(1,"B",17);
    bool rejected = false;
    try { metro.checkIn(1,"C",18); }
    catch (const std::logic_error&) { rejected = true; }
    CHECK(rejected);
    rejected = false;
    try { metro.checkOut(1,"A",17); }
    catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);
    metro.checkOut(1,"A",24);
    CHECK(metro.getAverageTime("B","A") == 7);
    CHECK(metro.getAverageTime("A","B") == 11.5);
    UndergroundSystem many;
    for (int i = 1; i <= 5000; ++i) many.checkIn(i,"X",i);
    for (int i = 1; i <= 5000; ++i) many.checkOut(i,"Y",900000+i);
    CHECK(many.getAverageTime("X","Y") == 900000);
}
