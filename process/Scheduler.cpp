#include "Scheduler.h"
#include <iostream>
#include <thread>
#include <chrono>

std::shared_ptr<Process> Scheduler::createProcess(const std::string& name, int priority, int burstTime) {
    auto p = std::make_shared<Process>(name, priority, burstTime);
    {
        std::lock_guard<std::mutex> lock(mtx);
        allProcesses.push_back(p);
        readyQueue.push(p);
    }
    std::cout << "Created process: " << name << " (PID " << p->getPID() << ")\n";
    return p;
}

void Scheduler::listProcesses() const {
    std::cout << "\nPID\tName\tPriority\tState\tBurst\n";
    for (auto& p : allProcesses) {
        std::string state;
        switch (p->getState()) {
            case ProcessState::Ready: state = "Ready"; break;
            case ProcessState::Running: state = "Running"; break;
            case ProcessState::Terminated: state = "Terminated"; break;
        }
        std::cout << p->getPID() << "\t" << p->getName() << "\t" << p->getPriority()
                  << "\t\t" << state << "\t" << p->getBurstTime() << "\n";
    }
}

void Scheduler::runRoundRobin(int timeSliceMs) {
    while (!readyQueue.empty()) {
        auto p = readyQueue.front();
        readyQueue.pop();

        if (p->getState() == ProcessState::Terminated) continue;

        p->setState(ProcessState::Running);
        std::cout << "[CPU] Running PID " << p->getPID() << " (" << p->getName() << ")\n";

        std::this_thread::sleep_for(std::chrono::milliseconds(timeSliceMs));
        p->runOneCycle();

        if (p->getState() != ProcessState::Terminated) {
            p->setState(ProcessState::Ready);
            readyQueue.push(p);
        } else {
            std::cout << "→ Process " << p->getPID() << " finished\n";
        }
    }
}

void Scheduler::killProcess(int pid) {
    for (auto& p : allProcesses) {
        if (p->getPID() == pid && p->getState() != ProcessState::Terminated) {
            p->setState(ProcessState::Terminated);
            std::cout << "Killed process " << pid << "\n";
            return;
        }
    }
    std::cout << "Process not found.\n";
}
