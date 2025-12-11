#ifndef __MysqlDefine_H__
#define __MysqlDefine_H__

#include "macro.h"
#include <stdint.h>

#ifdef _MYSQL_API_EXPORT
#define MYSQL_API_EXPORT API_EXPORT
#else
#define MYSQL_API_EXPORT
#endif

#endif // __MysqlDefine_H__
