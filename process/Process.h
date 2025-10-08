

#pragma once
#include <string>
#include <atomic>

enum class ProcessState { Ready, Running, Terminated };

class Process {
private:
    static std::atomic<int> nextPID;
    int pid;
    std::string name;
    int priority;
    int burstTime;
    ProcessState state;

public:
    Process(const std::string& name, int priority = 1, int burstTime = 1);
    int getPID() const;
    std::string getName() const;
    int getPriority() const;
    int getBurstTime() const;
    ProcessState getState() const;
    void setState(ProcessState newState);
    void runOneCycle();
};
