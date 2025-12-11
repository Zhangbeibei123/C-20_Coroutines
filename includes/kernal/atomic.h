#ifndef __ATOMIC_H__
#define __ATOMIC_H__

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

#include <stdint.h>
#include <intrin.h>

static inline long atomic_inc_long(volatile long *val)
{
    return _InterlockedIncrement(val);
}

static inline long atomic_dec_long(volatile long *val)
{
    return _InterlockedDecrement(val);
}

static inline long atomic_set_long(volatile long *ptr, long val)
{
    return (long)_InterlockedExchange(ptr, (long)val);
}

static inline long atomic_load_long(const volatile long *ptr)
{
    return (long)_InterlockedOr((volatile long *)ptr, 0);
}

static inline bool atomic_compare_swap_long(volatile long *val, long old_val,
                                            long new_val)
{
    return _InterlockedCompareExchange(val, new_val, old_val) == old_val;
}

static inline bool atomic_set_bool(volatile bool *ptr, bool val)
{
    return !!_InterlockedExchange8((volatile char *)ptr, (char)val);
}

static inline bool atomic_load_bool(const volatile bool *ptr)
{
    return !!_InterlockedOr8((volatile char *)ptr, 0);
}

static inline char atomic_set_char(volatile char *ptr, char val)
{
    return _InterlockedExchange8(ptr, val);
}

static inline char atomic_load_char(volatile char *ptr)
{
    return _InterlockedOr8(ptr, 0);
}

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif // __ATOMIC_H__
