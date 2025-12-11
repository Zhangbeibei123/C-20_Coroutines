#ifndef __FRAMEWORK_PLUGIN_H__
#define __FRAMEWORK_PLUGIN_H__

#include "framework.h"

C_API_EXPORT int32_t plugin_module_level();

C_API_EXPORT const char *plugin_module_name();

C_API_EXPORT const char *plugin_module_desc();

C_API_EXPORT bool plugin_module_load(struct FrameworkModule *m);

C_API_EXPORT bool plugin_module_unload(struct FrameworkModule *m);

#include "log/YULog.h"

#define PLUGIN_LOG(level) LOG_LINE(level, plugin_module_name())
#define PLUGIN_TRANCE(...) PLUGIN_LOG(LOG_LEVEL_TRANCE)
#define PLUGIN_DEBUG(...) PLUGIN_LOG(LOG_LEVEL_DEBUG)
#define PLUGIN_INFO(...) PLUGIN_LOG(LOG_LEVEL_INFO)
#define PLUGIN_WARNING(...) PLUGIN_LOG(LOG_LEVEL_WARNING)
#define PLUGIN_ERROR(...) PLUGIN_LOG(LOG_LEVEL_ERROR)
#define PLUGIN_FATAL(...) PLUGIN_LOG(LOG_LEVEL_FATAL)

#endif // __FRAMEWORK_PLUGIN_H__
