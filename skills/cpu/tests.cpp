#include "solution.hpp"
#include "check.hpp"

#include <map>
#include <sstream>

std::vector<int> order(const Result& result) {
    std::vector<int> output;
    for (auto s : result.history)
        for (int t = s.start; t < s.end; ++t) output.push_back(s.id);
    return output;
}

int main() {
    Simulation example({{1,0,6,3}, {2,1,2,2}, {3,2,1,1}});
    auto fcfs = example.run(FCFSScheduler{});
    CHECK(order(fcfs) == std::vector<int>({1,1,1,1,1,1,2,2,3}));
    CHECK(fcfs.statistics.waiting == 11.0/3);
    CHECK(fcfs.statistics.turnaround == 20.0/3);
    CHECK(order(example.run(SJFScheduler{})) == std::vector<int>({1,1,1,1,1,1,3,2,2}));
    CHECK(order(example.run(SRTFScheduler{})) == std::vector<int>({1,2,2,3,1,1,1,1,1}));
    auto rr = example.run(RoundRobinScheduler(2));
    CHECK(order(rr) == std::vector<int>({1,1,2,2,3,1,1,1,1}));
    CHECK(rr.statistics.response == 1);
    Simulation ties({{4,2,2,1},{2,2,1,3},{1,2,2,1}});
    std::ostringstream stream;
    ConsoleLogger logger(stream);
    StatisticsCollector stats;
    auto pr = ties.run(PriorityScheduler{}, {&stats,&logger});
    CHECK(order(pr) == std::vector<int>({0,0,1,1,4,4,2}));
    CHECK(stats.busyTime() == 5 && stats.idleTime() == 2);
    CHECK(stream.str().find("[0,2) idle") == 0);
    CHECK(Simulation({}).run(FCFSScheduler{}).history.empty());
    bool rejected = false;
    try { SchedulerFactory::create("RR",0); } catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);
    rejected = false;
    try { Simulation invalid({{1,0,1,1},{1,1,1,2}}); } catch (const std::invalid_argument&) { rejected = true; }
    CHECK(rejected);

    for (unsigned seed = 0; seed < 80; ++seed) {
        auto input = WorkloadGenerator::generate(seed,20);
        Simulation simulation(input);
        for (auto name : {"FCFS","SJF","RR","Priority","SRTF"}) {
            auto scheduler = SchedulerFactory::create(name);
            auto run = simulation.run(*scheduler);
            int now = 0;
            std::map<int,int> used, last;
            for (auto s : run.history) {
                CHECK(s.start == now && s.end > s.start);
                if (s.id) {
                    const auto& p = input.at(s.id-1);
                    CHECK(s.start >= p.arrival);
                    used[s.id] += s.end-s.start;
                    last[s.id] = s.end;
                } else {
                    for (auto p : input) CHECK(p.arrival >= s.end || used[p.id] == p.burst);
                }
                now = s.end;
            }
            for (const auto& job : run.jobs) {
                auto p = job.process;
                CHECK(used[p.id] == p.burst && job.finish == last[p.id]);
                CHECK(job.remaining == 0 && job.firstRun >= p.arrival);
                CHECK(job.finish >= job.firstRun + p.burst);
            }
        }
    }
}
