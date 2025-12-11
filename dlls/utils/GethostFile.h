#ifndef _GETHOSTFILE_H_
#define _GETHOSTFILE_H_

#include <winsock2.h>
#include <windows.h>
#include <conio.h>
#include <stdio.h>
#include <string>
#include <VersionHelpers.h>

#pragma comment(lib, "Ws2_32.lib")
#pragma warning(disable : 4996)
#pragma warning(disable : 4293)

#include "macro.h"
#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

UTILS_API_EXPORT void GetFistLocalIP(char *loclaName, char *loaclip);

UTILS_API_EXPORT BOOL GetOsInfor(std::string &szOsName);

#define SystemBasicInformation 0
#define SystemPerformanceInformation 2
#define SystemTimeInformation 3

#define Li2Double(x) ((double)((x).HighPart) * 4.294967296E9 + (double)((x).LowPart))

typedef struct
{
    DWORD dwUnknown1;
    ULONG uKeMaximumIncrement;
    ULONG uPageSize;
    ULONG uMmNumberOfPhysicalPages;
    ULONG uMmLowestPhysicalPage;
    ULONG uMmHighestPhysicalPage;
    ULONG uAllocationGranularity;
    PVOID pLowestUserAddress;
    PVOID pMmHighestUserAddress;
    ULONG uKeActiveProcessors;
    BYTE bKeNumberProcessors;
    BYTE bUnknown2;
    WORD wUnknown3;
} SYSTEM_BASIC_INFORMATION;

typedef struct
{
    LARGE_INTEGER liIdleTime;
    DWORD dwSpare[76];
} SYSTEM_PERFORMANCE_INFORMATION;

typedef struct
{
    LARGE_INTEGER liKeBootTime;
    LARGE_INTEGER liKeSystemTime;
    LARGE_INTEGER liExpTimeZoneBias;
    ULONG uCurrentTimeZoneId;
    DWORD dwReserved;
} SYSTEM_TIME_INFORMATION;

typedef LONG(WINAPI *PROCNTQSI)(UINT, PVOID, ULONG, PULONG);

class UTILS_API_EXPORT CCpuInfo
{
public:

    static unsigned GetMHZ(void);


    static DWORD CompareFileTime(FILETIME time1, FILETIME time2);

    static double GetcpuUse();
};

class UTILS_API_EXPORT CMemInfo
{
public:
    static INT64 GetMemSize();

    static DWORD GetMemUseBFB();

    static bool GetDiskSize(const char *szPath /*ÅÌ·ûc:\\*/,
                            DWORD &dwTotalDiskSpace, DWORD &dwFreeDiskSpace, DWORD &dwUsedDiskSpace);
};

#endif