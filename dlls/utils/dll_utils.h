#ifndef __DLL_UTILS_H__
#define __DLL_UTILS_H__

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

class UTILS_API_EXPORT DllUtils
{
public:
    static void *dllOpen(const char *path, int flag);

    static void *dllSymbol(void *dll, const char *funcName);

    static void dllClose(void *dll);
};

#endif // __DLL_UTILS_H__
