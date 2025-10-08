#pragma once
#include "Process.h"
#include <queue>
#include <vector>
#include <memory>
#include <mutex>

class Scheduler {
private:
    std::queue<std::shared_ptr<Process>> readyQueue;
    std::vector<std::shared_ptr<Process>> allProcesses;
    std::mutex mtx;

public:
    std::shared_ptr<Process> createProcess(const std::string& name, int priority = 1, int burstTime = 3);
    void listProcesses() const;
    void runRoundRobin(int timeSliceMs = 1000);
    void killProcess(int pid);
};
