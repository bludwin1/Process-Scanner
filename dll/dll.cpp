#include <windows.h>
#include <cstdio>

DWORD WINAPI HelloThread(LPVOID)
{
    AllocConsole();

    FILE* stream;
    freopen_s(&stream, "CONOUT$", "w", stdout);

    printf("Hello World!\n");

    return 0;
}

BOOL APIENTRY DllMain(
    HMODULE hModule,
    DWORD reason,
    LPVOID reserved)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hModule);
        CreateThread(NULL, 0, HelloThread, NULL, 0, NULL);
    }

    return TRUE;
}
