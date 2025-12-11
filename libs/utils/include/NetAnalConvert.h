#pragma once

#include "def/UIProtocolBase.h"

#include <vector>
#include <string>
#include <assert.h>

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

typedef struct
{
	uint16_t valuedata : 13; 
	uint16_t exp : 2;        
	uint16_t mark : 1;       
}ST_NETANAL; 

UTILS_API_EXPORT bool bEnlarge10(uint16_t ucAnalType);

UTILS_API_EXPORT float GetNetSinglAnalDataValue(const unsigned char *szbuf, uint16_t ucAnalType, uint16_t wsn);

UTILS_API_EXPORT float GetNetSinglCurveDataValue(const unsigned char *szbuf, uint16_t ucAnalType, uint16_t wsn);

UTILS_API_EXPORT void GetNetSingleCurveDataBuf(uint8_t ucAnalType, uint16_t wsn, float fvalue, void* szretbuf);

UTILS_API_EXPORT void GetNetRealSingleAnalDataBuf(uint16_t ucAnalType, uint16_t wsn, float fvalue, void* szretbuf);

enum EHaveState : uint8_t
{
    HS_NULL = 0, 
    HS_FL_TZ,    
    HS_DW_FW,    
    HS_ZFX_FFX,  
    HS_LIGHT,    
};

enum EAnalogState : uint8_t
{
	ANALOG_NULL,	
	ANALOG_TL,		
	ANALOG_FL,		
	ANALOG_DW,		
	ANALOG_FW,		
	ANALOG_ZFX,		
	ANALOG_FFX,		
	ANALOG_LIGHT,	
	ANALOG_BHJ,		
};


UTILS_API_EXPORT EHaveState analogTypeGetState(uint16_t ucAnalType);

UTILS_API_EXPORT bool analogStateForKGLType(uint16_t kglType);

UTILS_API_EXPORT bool analogStateForKGLType(std::vector<int32_t> veckglType);




UTILS_API_EXPORT std::string translateMnlState(const EAnalogState eMnlState);
