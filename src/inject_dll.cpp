#include "../include/inject_dll.h"
#include "../include/portable_file_dialogs.h"

#include <Windows.h>
#include <cstdint>
#include <VersionHelpers.h>

#define CREATE_THREAD_ACCESS (PROCESS_CREATE_THREAD | PROCESS_QUERY_INFORMATION | PROCESS_VM_OPERATION | PROCESS_VM_WRITE | PROCESS_VM_READ)

void InjectDLL(uint32_t ProcessID) {
	if (!IsWindowsXPOrGreater()) return; //Make sure that the user is able to use the function
	if (!ProcessID) return; //Make sure a process is actually selected

	auto DLL = pfd::open_file("Select a DLL to inject", ".", { "DLL Files (.dll)", "*.dll" }).result();
	if (DLL.empty()) return; //Make sure a DLL was actually selected

	std::string Path = DLL[0];

	HANDLE Process = OpenProcess(CREATE_THREAD_ACCESS, FALSE, ProcessID);
	if (!Process) { //Make sure that OpenProcess succeeded
		CloseHandle(Process);
		return;
	}

	LPVOID LoadLibAddy = (LPVOID)GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryA");
	if (!LoadLibAddy) { //Make sure that GetProcAddress succeeded
		CloseHandle(Process);
		return;
	}

	LPVOID RemoteString = (LPVOID)VirtualAllocEx(Process, NULL, Path.size() + 1, MEM_COMMIT, PAGE_READWRITE);
	if (!RemoteString) { //Make sure that VirtualAllocEx succeeded
		CloseHandle(Process);
		return;
	}

	WriteProcessMemory(Process, RemoteString, Path.c_str(), Path.size() + 1, NULL);
	HANDLE Thread = CreateRemoteThread(Process, 0, 0, (LPTHREAD_START_ROUTINE)LoadLibAddy, RemoteString, 0, NULL);

	WaitForSingleObject(Thread, INFINITE);

	VirtualFreeEx(Process, RemoteString, 0, MEM_RELEASE);
	CloseHandle(Process);

	return;
}
