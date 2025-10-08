#include "process/Scheduler.h"
#include "memory/MemoryManager.h"
#include "filesystem/FileSystem.h"
#include <iostream>
#include <sstream>

int main(){
    Scheduler scheduler;
    MemoryManager memory(6);
    FileSystem fs;

    std::string cmdLine;
    std::cout<<"=== Mini OS Simulator ===\n";

    while(true){
        std::cout<<"os> ";
        std::getline(std::cin,cmdLine);
        std::stringstream ss(cmdLine);
        std::string cmd; ss>>cmd;

        if(cmd=="exit") break;
        else if(cmd=="create"){ std::string name; int pri=1, burst=3; ss>>name>>pri>>burst; scheduler.createProcess(name,pri,burst);}
        else if(cmd=="kill"){ int pid; ss>>pid; scheduler.killProcess(pid); memory.deallocate(pid);}
        else if(cmd=="list") scheduler.listProcesses();
        else if(cmd=="run") scheduler.runRoundRobin(500);
        else if(cmd=="alloc"){ int pid,pages; ss>>pid>>pages; memory.allocate(pid,pages);}
        else if(cmd=="mem") memory.showMemoryMap();
        else if(cmd=="access"){ int pid,page; ss>>pid>>page; memory.accessPage(pid,page);}
        else if(cmd=="mkdir"){ std::string name; ss>>name; fs.mkdir(name);}
        else if(cmd=="createFile"){ std::string name; ss>>name; fs.createFile(name);}
        else if(cmd=="write"){ std::string name,data; ss>>name; std::getline(ss,data); fs.writeFile(name,data.substr(1));}
        else if(cmd=="read"){ std::string name; ss>>name; fs.readFile(name);}
        else if(cmd=="ls") fs.ls();
        else if(cmd=="rm"){ std::string name; ss>>name; fs.rm(name);}
        else std::cout<<"Unknown command\n";
    }

    return 0;
}
