#include "../include/process_scanner.h"
#include "../include/psapi_fix.h"
#include <iostream>
#include <string>
#include <vector>
#include <Windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <cmath>

std::vector<Process> GetProcesses() {
    HANDLE Handle = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); //Returns a snapshot of every running process
    PROCESSENTRY32 ProcessGrabbed; //Where we store the process from the snapshot
    std::vector<Process> ProcessList;

    if (!Handle) {
        std::cout << GetLastError();
        return ProcessList;
    }

    ProcessGrabbed.dwSize = sizeof(PROCESSENTRY32); //dwSize isnt automatically set and Process32First needs it.. really weird

    if (!Process32First(Handle, &ProcessGrabbed)) {
        CloseHandle(Handle);
        return ProcessList;
    }

    do {
        Process process;
        process.ProcessID = ProcessGrabbed.th32ProcessID;
        process.ProcessName = ProcessGrabbed.szExeFile;
        ProcessList.push_back(process);
    } while (Process32Next(Handle, &ProcessGrabbed));

    CloseHandle(Handle);
    return ProcessList;
}

bool KillProcess(Process process) {
    HANDLE ProcessHandle = OpenProcess(PROCESS_TERMINATE, FALSE, static_cast<DWORD>(process.ProcessID));
    if (ProcessHandle == nullptr) return FALSE;

    BOOL Result = TerminateProcess(ProcessHandle, 0);
    if (Result != TRUE) return FALSE;

    CloseHandle(ProcessHandle);

    return TRUE;
}

float GetProcessMemory(const Process& process) {
    HANDLE ProcessHandle = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, static_cast<DWORD>(process.ProcessID));
    if (ProcessHandle == nullptr) return -1.0f;

    PROCESS_MEMORY_COUNTERS_EX2 MemoryCounters;
    MemoryCounters.cb = sizeof(MemoryCounters);
    float CurrentMemoryBytes;
    float CurrentMemoryMBs;
    float RoundedMemory;

    if (GetProcessMemoryInfo(ProcessHandle, reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&MemoryCounters), sizeof(MemoryCounters))) {
        CurrentMemoryBytes = MemoryCounters.PrivateWorkingSetSize;
        CurrentMemoryMBs = CurrentMemoryBytes / (1024.0 * 1024.0);
        RoundedMemory = round(CurrentMemoryMBs * 10) / 10;
        CloseHandle(ProcessHandle);
        return RoundedMemory;
    }

    CloseHandle(ProcessHandle);
    return -1.0f;
}
