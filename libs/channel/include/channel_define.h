#ifndef __CHANNEL_DEFINE_H__
#define __CHANNEL_DEFINE_H__

#include "macro.h"
#include <stdint.h>

#ifdef _CHANNEL_API_EXPORT
#define CHANNEL_API_EXPORT API_EXPORT
#else
#define CHANNEL_API_EXPORT
#endif

enum ChannelState
{
    CHANNEL_STATE_DISCONNECTED,
    CHANNEL_STATE_CONNECTED,
};

enum UnpackType
{
    UNPACK_TYPE_FIXED_LENGTH,
    UNPACK_TYPE_LENGTH_FIELD,
    UNPACK_TYPE_DELIMITER,
};

enum UnpackCoding
{
    UNPACK_CODING_LITTEL_ENDIAN = 0x1234,
    UNPACK_CODING_BIG_ENDIAN = 0x4321,
};



#endif // __CHANNEL_DEFINE_H__
