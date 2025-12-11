#ifndef __GUIDUTILS_H__
#define __GUIDUTILS_H__

#include <stdint.h>
#include <string>

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

class UTILS_API_EXPORT CGUIDUtils
{

public:
    static uint64_t NewAlarmId(const std::string &alarmId);
};

#endif // __GUIDUTILS_H__