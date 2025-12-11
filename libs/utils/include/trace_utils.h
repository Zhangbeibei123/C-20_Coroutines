#ifndef __TRACE_UTILS_H__
#define __TRACE_UTILS_H__

#include <string>

#include "macro.h"
#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

class UTILS_API_EXPORT BackTrace
{
public:
    static std::string buildBacktrace();
};

#endif // __TRACE_UTILS_H__
