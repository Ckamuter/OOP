#pragma once
#include <algorithm>
#include <deque>
#include <memory>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

struct Process {
    int id, arrival, burst, priority;
};

struct Job {
    Process process;
    int remaining;
    int firstRun = -1;
    int finish = -1;
    explicit Job(Process p) : process(p), remaining(p.burst) {}
};

class ProcessQueue {
    std::deque<std::size_t> waiting;
public:
    bool empty() const { return waiting.empty(); }
    void add(std::size_t index) { waiting.push_back(index); }

    std::size_t front() {
        if (empty()) throw std::logic_error("Empty queue");
        auto index = waiting.front();
        waiting.pop_front();
        return index;
    }

    template<class Rank>
    std::size_t takeBest(Rank rank) {
        if (empty()) throw std::logic_error("Empty queue");
        auto it = std::min_element(waiting.begin(), waiting.end(),
            [&](std::size_t a, std::size_t b) { return rank(a) < rank(b); });
        auto index = *it;
        waiting.erase(it);
        return index;
    }
};

class IScheduler {
public:
    virtual ~IScheduler() = default;
    virtual std::string name() const = 0;
    virtual std::size_t choose(ProcessQueue& ready, const std::vector<Job>& jobs) const = 0;
    virtual int slice(const Job& job) const { return job.remaining; }
};

class FCFSScheduler final : public IScheduler {
public:
    std::string name() const override { return "FCFS"; }
    std::size_t choose(ProcessQueue& ready, const std::vector<Job>&) const override {
        return ready.front();
    }
};

class RoundRobinScheduler final : public IScheduler {
    int quantum;
public:
    explicit RoundRobinScheduler(int q) : quantum(q) {
        if (q < 1) throw std::invalid_argument("Nonpositive quantum");
    }
    std::string name() const override { return "RR"; }
    std::size_t choose(ProcessQueue& ready, const std::vector<Job>&) const override {
        return ready.front();
    }
    int slice(const Job& job) const override { return std::min(quantum, job.remaining); }
};

class RankedScheduler : public IScheduler {
    virtual int rank(const Job& job) const = 0;
public:
    std::size_t choose(ProcessQueue& ready, const std::vector<Job>& jobs) const final {
        return ready.takeBest([&](std::size_t i) {
            const auto& job = jobs.at(i);
            return std::make_tuple(rank(job), job.process.arrival, job.process.id);
        });
    }
};

class SJFScheduler final : public RankedScheduler {
    int rank(const Job& job) const override { return job.process.burst; }
public:
    std::string name() const override { return "SJF"; }
};

class PriorityScheduler final : public RankedScheduler {
    int rank(const Job& job) const override { return job.process.priority; }
public:
    std::string name() const override { return "Priority"; }
};

class SRTFScheduler final : public RankedScheduler {
    int rank(const Job& job) const override { return job.remaining; }
public:
    std::string name() const override { return "SRTF"; }
    int slice(const Job&) const override { return 1; }
};

class SchedulerFactory {
public:
    static std::unique_ptr<IScheduler> create(const std::string& name, int quantum = 2) {
        if (name == "FCFS") return std::make_unique<FCFSScheduler>();
        if (name == "SJF") return std::make_unique<SJFScheduler>();
        if (name == "RR") return std::make_unique<RoundRobinScheduler>(quantum);
        if (name == "Priority") return std::make_unique<PriorityScheduler>();
        if (name == "SRTF") return std::make_unique<SRTFScheduler>();
        throw std::invalid_argument("Unknown scheduling algorithm");
    }
};
