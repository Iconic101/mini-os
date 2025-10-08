#pragma once
#include <unordered_map>
#include <queue>
#include <vector>
#include <iostream>

struct PageTableEntry {
    int pageNumber;
    int frameNumber;
    bool valid;
};

class MemoryManager {
private:
    int totalFrames;
    std::vector<int> physicalMemory; // frame -> PID
    std::queue<int> frameQueue;      // FIFO
    std::unordered_map<int, std::vector<PageTableEntry>> pageTables;

public:
    MemoryManager(int totalFrames = 6);
    void allocate(int pid, int numPages);
    void deallocate(int pid);
    void accessPage(int pid, int pageNumber);
    void showMemoryMap() const;
};
