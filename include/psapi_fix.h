/*
 *
 *  I HAD TO REDEFINE THIS STUPID FUNCTION BECAUSE MY PSAPI DIDNT HAVE IT FOR SOME REASON
 *
 */

#pragma once

#include <Windows.h>
#include <Psapi.h>

#ifndef PPROCESS_MEMORY_COUNTERS_EX2

typedef struct _PROCESS_MEMORY_COUNTERS_EX2 {
    DWORD cb;
    DWORD PageFaultCount;
    SIZE_T PeakWorkingSetSize;
    SIZE_T WorkingSetSize;
    SIZE_T QuotaPeakPagedPoolUsage;
    SIZE_T QuotaPagedPoolUsage;
    SIZE_T QuotaPeakNonPagedPoolUsage;
    SIZE_T QuotaNonPagedPoolUsage;
    SIZE_T PagefileUsage;
    SIZE_T PeakPagefileUsage;
    SIZE_T PrivateUsage;
    SIZE_T PrivateWorkingSetSize;
    ULONG64 SharedCommitUsage;
} PROCESS_MEMORY_COUNTERS_EX2;

typedef PROCESS_MEMORY_COUNTERS_EX2* PPROCESS_MEMORY_COUNTERS_EX2;

#endif
