#pragma once
#include <algorithm>
#include <deque>
#include <list>
#include <map>
#include <memory>
#include <set>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

struct Packet {
    int source, destination, timestamp;
    int priority = 0;
    auto key() const { return std::make_tuple(source, destination, timestamp); }
};

using Packets = std::list<Packet>;

class IQueueStrategy {
public:
    virtual ~IQueueStrategy() = default;
    // Вызывается только для непустой очереди.
    virtual Packets::const_iterator choose(const Packets& queue) = 0;
};

class FIFOQueue final : public IQueueStrategy {
public:
    Packets::const_iterator choose(const Packets& q) override { return q.begin(); }
};

class PriorityQueue final : public IQueueStrategy {
public:
    Packets::const_iterator choose(const Packets& q) override {
        return std::max_element(q.begin(), q.end(), [](const Packet& a, const Packet& b) {
            return a.priority < b.priority;
        });
    }
};

class RoundRobinQueue final : public IQueueStrategy {
    int previous = 0;
public:
    Packets::const_iterator choose(const Packets& q) override {
        auto after = q.end();
        auto first = q.begin();
        for (auto it = q.begin(); it != q.end(); ++it) {
            if (it->source < first->source) first = it;
            if (it->source > previous && (after == q.end() || it->source < after->source))
                after = it;
        }
        auto selected = after == q.end() ? first : after;
        previous = selected->source;
        return selected;
    }
};

class DestinationIndex {
    std::map<int, std::deque<int>> times;
public:
    void add(const Packet& p) { times[p.destination].push_back(p.timestamp); }
    void remove(const Packet& p) {
        auto& stamps = times.at(p.destination);
        if (stamps.front() == p.timestamp) stamps.pop_front();
        else stamps.erase(std::lower_bound(stamps.begin(), stamps.end(), p.timestamp));
        if (stamps.empty()) times.erase(p.destination);
    }
    int count(int destination, int start, int end) const {
        auto it = times.find(destination);
        if (it == times.end() || start > end) return 0;
        const auto& stamps = it->second;
        auto first = std::lower_bound(stamps.begin(), stamps.end(), start);
        auto after = std::upper_bound(stamps.begin(), stamps.end(), end);
        return static_cast<int>(after - first);
    }
};

class PacketBuffer {
    Packets packets;
    std::set<std::tuple<int, int, int>> keys;
    DestinationIndex index;
    std::size_t capacity;
    int lastTime = 0;

    Packet extract(Packets::const_iterator it) {
        Packet p = *it;
        index.remove(p);
        keys.erase(p.key());
        packets.erase(it);
        return p;
    }
public:
    explicit PacketBuffer(int limit) : capacity(static_cast<std::size_t>(limit)) {
        if (limit <= 0) throw std::invalid_argument("Capacity must be positive");
    }
    bool insert(Packet p) {
        if (p.timestamp < lastTime) throw std::invalid_argument("Time went backwards");
        if (keys.count(p.key())) return false;
        if (packets.size() == capacity) extract(packets.begin());
        packets.push_back(p);
        keys.insert(p.key());
        index.add(p);
        lastTime = p.timestamp;
        return true;
    }
    bool empty() const { return packets.empty(); }
    int count(int dest, int a, int b) const { return index.count(dest, a, b); }
    Packet take(IQueueStrategy& policy) {
        if (empty()) throw std::logic_error("Empty buffer");
        return extract(policy.choose(packets));
    }
};

struct RouterStatistics {
    int accepted = 0, forwarded = 0, duplicates = 0;
};

class Router {
    PacketBuffer buffer;
    std::unique_ptr<IQueueStrategy> policy;
    RouterStatistics stats;
public:
    explicit Router(int memoryLimit,
                    std::unique_ptr<IQueueStrategy> strategy = std::make_unique<FIFOQueue>())
        : buffer(memoryLimit), policy(std::move(strategy)) {
        if (!policy) throw std::invalid_argument("Missing policy");
    }
    bool addPacket(int source, int destination, int timestamp, int priority = 0) {
        if (!buffer.insert({source, destination, timestamp, priority})) {
            ++stats.duplicates;
            return false;
        }
        ++stats.accepted;
        return true;
    }
    std::vector<int> forwardPacket() {
        if (buffer.empty()) return {};
        Packet p = buffer.take(*policy);
        ++stats.forwarded;
        return {p.source, p.destination, p.timestamp};
    }
    int getCount(int destination, int startTime, int endTime) const {
        return buffer.count(destination, startTime, endTime);
    }
    RouterStatistics statistics() const { return stats; }
};
