#ifndef __NUM2STRING_H__
#define __NUM2STRING_H__

#include <stdint.h>

#include "macro.h"

#ifdef _LOG_API_EXPORT
#define LOG_API_EXPORT API_EXPORT
#else
#define LOG_API_EXPORT
#endif

LOG_API_EXPORT size_t u2a(uint64_t number, char *to);
LOG_API_EXPORT size_t i2a(int64_t number, char *to);

static inline size_t u16toa(uint16_t n, char *to) { return u2a(n, to); }
static inline size_t u32toa(uint32_t n, char *to) { return u2a(n, to); }
static inline size_t u64toa(uint64_t n, char *to) { return u2a(n, to); }

static inline size_t i16toa(int16_t n, char *to) { return i2a(n, to); }
static inline size_t i32toa(int32_t n, char *to) { return i2a(n, to); }
static inline size_t i64toa(int64_t n, char *to) { return i2a(n, to); }

#endif // __NUM2STRING_H__
