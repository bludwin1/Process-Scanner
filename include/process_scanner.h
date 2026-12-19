#pragma once
#ifndef PROCESS_SCANNER_H
#define PROCESS_SCANNER_H

#include <string>
#include <vector>
#include <cstdint>

struct Process {
    std::string ProcessName;
    uint32_t ProcessID;
};

std::vector<Process> GetProcesses();

bool KillProcess(Process process);

float GetProcessMemory(const Process& process);

#endif
