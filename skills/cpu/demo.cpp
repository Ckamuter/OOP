#include "solution.hpp"
#include <iostream>

int main() {
    Simulation example({{1,0,6,3}, {2,1,2,2}, {3,2,1,1}});
    ConsoleLogger trace(std::cout);
    StatisticsCollector counter;
    auto rr = SchedulerFactory::create("RR",2);
    std::cout << "RR q=2\n";
    example.run(*rr, {&trace, &counter});
    std::cout << "\nBusy: " << counter.busyTime() << ", idle: " << counter.idleTime() << '\n';

    auto jobs = WorkloadGenerator::generate(42, 8);
    std::cout << "Seed 42\nID arrival burst priority\n";
    for (auto p : jobs)
        std::cout << p.id << "  " << p.arrival << "       " << p.burst << "     " << p.priority << '\n';
    Simulation experiment(jobs);
    std::cout << "Algorithm        Wait   Turnaround  Response\n";
    for (auto name : {"FCFS","SJF","RR","Priority","SRTF"}) {
        auto scheduler = SchedulerFactory::create(name);
        ReportGenerator::print(std::cout, *scheduler, experiment.run(*scheduler));
    }
}
