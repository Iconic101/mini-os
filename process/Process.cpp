

#include "Process.h"
#include<iostream>
std::atomic<int> Process::nextPID{1};

Process::Process(const std::string& name, int priority, int burstTime)
    : pid(nextPID++), name(name), priority(priority), burstTime(burstTime), state(ProcessState::Ready) {}

int Process::getPID() const { return pid; }
std::string Process::getName() const { return name; }
int Process::getPriority() const { return priority; }
int Process::getBurstTime() const { return burstTime; }
ProcessState Process::getState() const { return state; }
void Process::setState(ProcessState newState) { state = newState; }

void Process::runOneCycle() {
    if (burstTime > 0) burstTime--;
    if (burstTime == 0) state = ProcessState::Terminated;
}
