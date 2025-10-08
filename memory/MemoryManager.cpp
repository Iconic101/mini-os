#include "MemoryManager.h"

MemoryManager::MemoryManager(int totalFrames) : totalFrames(totalFrames) {
    physicalMemory.assign(totalFrames, -1);
}

void MemoryManager::allocate(int pid, int numPages) {
    std::vector<PageTableEntry> table;
    std::cout << "Allocating " << numPages << " pages for PID " << pid << "\n";

    for (int i = 0; i < numPages; ++i) {
        int frame = -1;
        for (int f = 0; f < totalFrames; ++f) {
            if (physicalMemory[f] == -1) {
                frame = f;
                physicalMemory[f] = pid;
                frameQueue.push(f);
                break;
            }
        }

        if (frame == -1) {
            int oldFrame = frameQueue.front();
            frameQueue.pop();
            int oldPID = physicalMemory[oldFrame];
            physicalMemory[oldFrame] = pid;
            frame = oldFrame;
            frameQueue.push(frame);
            std::cout << "  Replaced frame " << oldFrame << " from PID " << oldPID << "\n";
        }

        table.push_back({i, frame, true});
    }

    pageTables[pid] = table;
}

void MemoryManager::deallocate(int pid) {
    std::cout << "Deallocating memory for PID " << pid << "\n";
    for (int f = 0; f < totalFrames; ++f) if (physicalMemory[f] == pid) physicalMemory[f] = -1;
    pageTables.erase(pid);
}

void MemoryManager::accessPage(int pid, int pageNumber) {
    if (pageTables.find(pid) == pageTables.end()) { std::cout << "PID " << pid << " has no memory allocated.\n"; return; }
    auto& table = pageTables[pid];
    if (pageNumber < 0 || pageNumber >= (int)table.size()) { std::cout << "Invalid page number\n"; return; }
    std::cout << "Accessed PID " << pid << " → Frame " << table[pageNumber].frameNumber << "\n";
}

void MemoryManager::showMemoryMap() const {
    std::cout << "\n=== Physical Memory ===\n";
    for (int i = 0; i < totalFrames; ++i) {
        if (physicalMemory[i] == -1) std::cout << "Frame " << i << ": EMPTY\n";
        else std::cout << "Frame " << i << ": PID " << physicalMemory[i] << "\n";
    }

    std::cout << "\n=== Page Tables ===\n";
    for (auto& [pid, table] : pageTables) {
        std::cout << "PID " << pid << " → ";
        for (auto& e : table) std::cout << "[Page " << e.pageNumber << " -> Frame " << e.frameNumber << "] ";
        std::cout << "\n";
    }
}
