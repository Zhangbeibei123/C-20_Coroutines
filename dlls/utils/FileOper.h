#ifndef _FILEOPER_H__
#define _FILEOPER_H__

#include <sys\\stat.h>
#include <iostream>
#include <string.h>
#include <windows.h>

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

UTILS_API_EXPORT unsigned long GetFileSize2(const char *filename);

UTILS_API_EXPORT bool FileExist(const char *FileName);

UTILS_API_EXPORT bool WriteFileDir(const char *filename, const unsigned char *pContext, int lenconst);

UTILS_API_EXPORT bool WriteFileAdd(const char *filename, const unsigned char *pContext, int lenconst);

UTILS_API_EXPORT int ReadFileAllData(unsigned char *szdest, unsigned long *pdestsize, const char *szSourfilepath);

UTILS_API_EXPORT int ReadFileAllData2(unsigned char *szdest, unsigned long destsize, const char *szSourfilepath);

UTILS_API_EXPORT int GetTextLinuNum(const char *szpath);

UTILS_API_EXPORT bool ReadTextLine(const char *szpath, int linesn, char *retbuf, int size);

#endif