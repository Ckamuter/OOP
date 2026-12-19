#pragma once
#include "scheduling.hpp"
#include <iomanip>
#include <ostream>
#include <random>
#include <set>
#include <utility>

struct Slice {
    int id, start, end; // ID 0 обозначает простой
};

class Clock {
    int time = 0;
public:
    int now() const { return time; }
    Slice advance(int id, int duration) {
        if (duration <= 0) throw std::logic_error("Time must advance");
        int start = time;
        time += duration;
        return {id, start, time};
    }
};

class CPU {
public:
    Slice execute(Job& job, int ticks, Clock& clock) const {
        if (ticks <= 0 || ticks > job.remaining) throw std::logic_error("Invalid time slice");
        if (job.firstRun < 0) job.firstRun = clock.now();
        auto event = clock.advance(job.process.id, ticks);
        job.remaining -= ticks;
        if (!job.remaining) job.finish = clock.now();
        return event;
    }
};

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void onSlice(const Slice& event) = 0;
};

class ConsoleLogger final : public IObserver {
    std::ostream& out;
public:
    explicit ConsoleLogger(std::ostream& stream) : out(stream) {}
    void onSlice(const Slice& s) override {
        out << '[' << s.start << ',' << s.end << ") ";
        if (s.id == 0) out << "idle";
        else out << "P" << s.id;
        out << ' ';
    }
};

class StatisticsCollector final : public IObserver {
    int busy = 0, idle = 0;
public:
    void onSlice(const Slice& s) override {
        if (s.id) busy += s.end - s.start;
        else idle += s.end - s.start;
    }
    int busyTime() const { return busy; }
    int idleTime() const { return idle; }
};

struct Statistics {
    double waiting = 0, turnaround = 0, response = 0;
    static Statistics calculate(const std::vector<Job>& jobs) {
        Statistics result;
        if (jobs.empty()) return result;
        for (const auto& job : jobs) {
            int turnaround = job.finish - job.process.arrival;
            result.waiting += turnaround - job.process.burst;
            result.turnaround += turnaround;
            result.response += job.firstRun - job.process.arrival;
        }
        double n = static_cast<double>(jobs.size());
        return {result.waiting/n, result.turnaround/n, result.response/n};
    }
};

struct Result {
    std::vector<Job> jobs;
    std::vector<Slice> history;
    Statistics statistics;
};

class Simulation {
    std::vector<Process> input;
public:
    explicit Simulation(std::vector<Process> processes) : input(std::move(processes)) {
        if (input.size() > 200) throw std::invalid_argument("Too many processes");
        std::set<int> ids;
        for (const auto& p : input) {
            if (p.id < 1 || !ids.insert(p.id).second || p.arrival < 0 ||
                p.arrival > 10000 || p.burst < 1 || p.burst > 1000)
                throw std::invalid_argument("Invalid process");
        }
        std::sort(input.begin(),input.end(),[](const auto& a, const auto& b) {
            return std::tie(a.arrival,a.id) < std::tie(b.arrival,b.id);
        });
    }

    Result run(const IScheduler& scheduler, const std::vector<IObserver*>& observers = {}) const {
        Result result;
        for (auto p : input) result.jobs.emplace_back(p);
        Clock clock;
        CPU cpu;
        ProcessQueue ready;
        std::size_t next = 0;
        auto admit = [&]() {
            while (next < input.size() && input[next].arrival <= clock.now())
                ready.add(next++);
        };
        auto record = [&](Slice event) {
            result.history.push_back(event);
            for (auto* observer : observers)
                if (observer) observer->onSlice(event);
        };
        while (next < input.size() || !ready.empty()) {
            if (ready.empty() && next < input.size() && input[next].arrival > clock.now())
                record(clock.advance(0, input[next].arrival - clock.now()));
            admit();
            auto index = scheduler.choose(ready, result.jobs);
            auto& job = result.jobs.at(index);
            record(cpu.execute(job, scheduler.slice(job), clock));
            // Новые процессы, в том числе на границе кванта, получают место раньше.
            admit();
            if (job.remaining) ready.add(index);
        }
        result.statistics = Statistics::calculate(result.jobs);
        return result;
    }
};

class WorkloadGenerator {
public:
    static std::vector<Process> generate(unsigned seed, int count) {
        if (count < 0 || count > 200) throw std::invalid_argument("Invalid process count");
        std::mt19937 rng(seed);
        std::vector<Process> jobs;
        for (int id = 1; id <= count; ++id)
            jobs.push_back({id, static_cast<int>(rng()%10), 1+static_cast<int>(rng()%9),
                            1+static_cast<int>(rng()%4)});
        return jobs;
    }
};

class ReportGenerator {
public:
    static void print(std::ostream& out, const IScheduler& scheduler, const Result& result) {
        const auto& s = result.statistics;
        out << std::left << std::setw(11) << scheduler.name() << std::right
            << std::fixed << std::setprecision(2) << std::setw(10) << s.waiting
            << std::setw(13) << s.turnaround << std::setw(10) << s.response << '\n';
    }
};
