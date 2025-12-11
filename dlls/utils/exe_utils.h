#ifndef __EXE_UTILS_H__
#define __EXE_UTILS_H__

#include <string>

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

class UTILS_API_EXPORT ExeUtils
{
public:
    static const std::string &getExePath();

    static const std::string &getExeName();

    static const std::string &getExeDirPath();

    static const std::string &getExeParentDirPath();
};

#endif // __EXE_UTILS_H__
