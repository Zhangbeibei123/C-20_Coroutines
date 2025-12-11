#ifndef _FLOATTYPEOPER_H__
#define _FLOATTYPEOPER_H__

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif


#define FLOATTYPE_F 0.000001f 

#define FLOATTYPE_D 0.0000000000000001 

#define FLOATTYPE_WD 0.001  

#define MNL_FVALUE_BREAK ((float)9998.88)  
#define MNL_FVALUE_INVALID ((float)9999.99)

enum EN_FLOATTYPECOM
{
    floatequal = 0,
    floatup = 1,
    floatlow = 2,
};

UTILS_API_EXPORT bool floatbzero(float fvalue);

UTILS_API_EXPORT bool doublebzero(double lfvalue);

UTILS_API_EXPORT EN_FLOATTYPECOM floatValue1CompValue2(float fvalue1, float fvalue2);

UTILS_API_EXPORT EN_FLOATTYPECOM DoubleValue1CompValue2(double lfvalue1, double lfvalue2);

UTILS_API_EXPORT float roundToTwoDecimalPlaces(float value);

UTILS_API_EXPORT float AverageValueCalculation(float value, float averegValue, uint32_t count, float precision = 100.0);
#endif