#pragma  once

#include <iostream>
#include <string.h>
#include <windows.h>

#pragma pack(push,8)
#include <TLHELP32.H>
#pragma pack(pop)

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

UTILS_API_EXPORT std::string GetExeFullPath();

UTILS_API_EXPORT std::string GetExeAllName();
"
UTILS_API_EXPORT std::string GetExeName();

UTILS_API_EXPORT std::string GetExeDir();

UTILS_API_EXPORT std::string GetExePDir();

UTILS_API_EXPORT std::string GetPDir(std::string strPath);