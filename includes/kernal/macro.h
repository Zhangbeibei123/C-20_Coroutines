#ifndef __MACRO_H__
#define __MACRO_H__

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
#ifdef _MSC_VER
#define API_EXPORT __declspec(dllexport)
#else
#define API_EXPORT
#endif
#else
#ifdef _MSC_VER
#define API_EXPORT __declspec(dllexport)
#else
#define API_EXPORT
#endif
#endif

#ifdef __cplusplus
#ifdef _MSC_VER
#define C_API_EXPORT extern "C" API_EXPORT
#else
#define C_API_EXPORT extern "C" API_EXPORT
#endif
#else
#ifdef _MSC_VER
#define C_API_EXPORT API_EXPORT
#else
#define C_API_EXPORT API_EXPORT
#endif
#endif

#ifdef _MSC_VER
#define MACRO_NO_RETURN __declspec(noreturn)
#else
#define MACRO_NO_RETURN __attribute__((noreturn))
#endif

#define MACRO_STRING(x) #x

#define MAKE_U16(high, low) ((uint16_t)(((uint8_t)(((uintptr_t)(low)) & 0xff)) | ((uint16_t)((uint8_t)(((uintptr_t)(high)) & 0xff))) << 8))

#define MAKE_U32(high, low) ((uint32_t)(((uint16_t)(((uintptr_t)(low)) & 0xffff)) | ((uint32_t)((uint16_t)(((uintptr_t)(high)) & 0xffff))) << 16))

#define MAKE_U64(high, low) ((uint64_t)(((uint32_t)(((uintptr_t)(low)) & 0xffffffff)) | ((uint64_t)((uint32_t)(((uintptr_t)(high)) & 0xffffffff))) << 32))

#define FLOAT_ZERO(val) (std::abs(val) < 0.000001f)
#define FLOAT_EQ(left, right) (std::abs((left) - (right)) < 0.000001f)
#define FLOAT_LT(left, right) ((left) < (right))
#define FLOAT_GT(left, right) ((left) > (right))
#define FLOAT_ELT(left, right) (FLOAT_LT(left, right) || FLOAT_EQ(left, right))
#define FLOAT_EGT(left, right) (FLOAT_GT(left, right) || FLOAT_EQ(left, right))

#endif // __MACRO_H__
