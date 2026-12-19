#pragma once
#include <map>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct Passenger { int id; };
struct Station { std::string name; };

struct Route {
    Station from, to;
    bool operator<(const Route& other) const {
        if (from.name != other.from.name) return from.name < other.from.name;
        return to.name < other.to.name;
    }
};

struct Trip {
    Passenger passenger;
    Route route;
    int start, end;
    int duration() const { return end - start; }
};

class RouteStats {
    long long total = 0;
    int count = 0;
public:
    void record(int duration) {
        total += duration;
        ++count;
    }
    double average() const {
        if (!count) throw std::logic_error("No completed trips");
        return static_cast<double>(total) / count;
    }
};

class TripHistory {
    std::vector<Trip> trips;
    std::map<Route, RouteStats> stats;
public:
    void record(const Trip& trip) {
        trips.push_back(trip);
        stats[trip.route].record(trip.duration());
    }
    double average(const Route& route) const { return stats.at(route).average(); }
    const Trip& latest() const {
        if (trips.empty()) throw std::logic_error("Empty history");
        return trips.back();
    }
};

class ITariff {
public:
    virtual ~ITariff() = default;
    virtual int fare(const Trip& trip) const = 0;
};

// Учебные цены в условных единицах.
class StandardTariff final : public ITariff {
public:
    int fare(const Trip& trip) const override { return 20 + 2 * trip.duration(); }
};
class StudentTariff final : public ITariff {
    StandardTariff base;
public:
    int fare(const Trip& trip) const override { return base.fare(trip) / 2; }
};
class UnlimitedTariff final : public ITariff {
public:
    int fare(const Trip&) const override { return 0; }
};

class UndergroundSystem {
    struct CheckIn { Station station; int time; };
    std::unordered_map<int, CheckIn> active;
    TripHistory history;
public:
    void checkIn(int id, std::string stationName, int t) {
        if (!active.emplace(id, CheckIn{{std::move(stationName)}, t}).second)
            throw std::logic_error("Already checked in");
    }
    void checkOut(int id, std::string stationName, int t) {
        auto it = active.find(id);
        if (it == active.end()) throw std::logic_error("No check-in");
        const auto& start = it->second;
        if (t <= start.time) throw std::invalid_argument("Invalid end time");
        history.record({{id}, {start.station, {std::move(stationName)}}, start.time, t});
        active.erase(it);
    }
    double getAverageTime(std::string from, std::string to) const {
        return history.average({{std::move(from)}, {std::move(to)}});
    }
    int lastFare(const ITariff& tariff) const { return tariff.fare(history.latest()); }
};
