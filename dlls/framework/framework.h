#ifndef __FRAMEWORK_H__
#define __FRAMEWORK_H__

#include <assert.h>

#include <thread>
#include <memory>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <functional>
#include <algorithm>

#include "macro.h"
#include "co/co_coroutine.h"
#include "co/co_worker.h"
#include "co/co_sleep.h"
#include "co/notify/co_notify.h"

#ifdef _FRAMEWORK_API_EXPORT
#define FRAMEWORK_API_EXPORT API_EXPORT
#else
#define FRAMEWORK_API_EXPORT
#endif

struct FrameworkModule
{
    std::string path;
    void *dll;

    int32_t (*level)();
    const char *(*name)();
    const char *(*desc)();
    bool (*load)(struct FrameworkModule *m);
    bool (*unload)(struct FrameworkModule *m);

    Coroutine<void> (*init)();
    Coroutine<void> (*run)();
    Coroutine<void> (*stop)();
};

struct Framework
{
    std::string pluginDirPath;
    std::vector<FrameworkModule> modules;
};

// ´´½¨FrameWork
FRAMEWORK_API_EXPORT Framework *frameworkInstance();

FRAMEWORK_API_EXPORT void frameworkInit(Framework *f, std::string pluginDirPath, std::string tag);

FRAMEWORK_API_EXPORT void frameworkStop(Framework *f);

FRAMEWORK_API_EXPORT void frameworkFree(Framework *f);

#endif // __FRAMEWORK_H__
