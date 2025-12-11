#ifndef __CHANNEL_UNPACK_H__
#define __CHANNEL_UNPACK_H__

#include "macro.h"
#include "channel_entity.h"
#include <string>
#include <vector>

class CHANNEL_API_EXPORT ChannelUnpack
{
public:
    ChannelUnpack() = default;
    virtual ~ChannelUnpack() = default;

public:
    virtual uint32_t buffLen() const = 0;

    virtual bool unpack(UnpackParams *params) const = 0;

    virtual bool check(WriteBuffer &buffer) const = 0;
};

class CHANNEL_API_EXPORT FixedLengthUnpack : public ChannelUnpack
{
public:
    FixedLengthUnpack(uint32_t bufLen, uint32_t fixedLen);
    ~FixedLengthUnpack();

    uint32_t buffLen() const override;

    bool unpack(UnpackParams *params) const override;

    bool check(WriteBuffer &buffer) const override;

private:
    struct Impl;
    Impl *m_impl;
};

class CHANNEL_API_EXPORT LengthFieldUnpack : public ChannelUnpack
{
public:
    LengthFieldUnpack(uint32_t bufLen, uint32_t maxLen, uint32_t lenOffset, uint32_t lenBytes, uint32_t lenCoding, uint32_t bodyOffset, uint32_t tailBytes);
    ~LengthFieldUnpack();

    uint32_t buffLen() const override;

    bool unpack(UnpackParams *params) const override;

    bool check(WriteBuffer &buffer) const override;

private:
    struct Impl;
    Impl *m_impl;
};

class CHANNEL_API_EXPORT WD20LengthFieldUnpack : public ChannelUnpack
{
public:
    WD20LengthFieldUnpack(uint32_t bufLen, uint32_t maxLen, uint32_t lenOffset, uint32_t lenBytes, uint32_t lenCoding, uint32_t bodyOffset, uint32_t tailBytes);
    ~WD20LengthFieldUnpack();

    uint32_t buffLen() const override;

    bool unpack(UnpackParams *params) const override;

    bool check(WriteBuffer &buffer) const override;

private:
    struct Impl;
    Impl *m_impl;
};



//带定位帧头校验
class CHANNEL_API_EXPORT LengthFieldUnpackEx : public ChannelUnpack
{
public:
    LengthFieldUnpackEx(uint32_t bufLen, uint32_t maxLen, uint32_t lenOffset, uint32_t lenBytes, uint32_t lenCoding, uint32_t bodyOffset, uint32_t tailBytes, std::string frameHeader);
    ~LengthFieldUnpackEx();

    uint32_t buffLen() const override;

    bool unpack(UnpackParams* params) const override;

    bool check(WriteBuffer& buffer) const override;

private:
    struct Impl;
    Impl* m_impl;
};

class CHANNEL_API_EXPORT DelimiterUnpack : public ChannelUnpack
{
public:
    DelimiterUnpack(uint32_t bufLen, uint32_t maxLen, char *delimiter, uint32_t delimiterBytes);
    ~DelimiterUnpack();

    uint32_t buffLen() const override;

    bool unpack(UnpackParams *params) const override;

    bool check(WriteBuffer &buffer) const override;

private:
    struct Impl;
    Impl *m_impl;
};

class CHANNEL_API_EXPORT ZNDS_LengthFieldUnpack : public ChannelUnpack
{
public:
	ZNDS_LengthFieldUnpack(uint32_t bufLen, uint32_t maxLen, uint32_t lenOffset, uint32_t lenCoding, uint32_t bodyOffset, uint32_t tailBytes);
	~ZNDS_LengthFieldUnpack();

	uint32_t buffLen() const override;

	bool unpack(UnpackParams* params) const override;

	bool check(WriteBuffer& buffer) const override;

private:
	struct Impl;
	Impl* m_impl;
};

 class CHANNEL_API_EXPORT ZNDS_LengthFieldUnpackEx : public ChannelUnpack
 { 
 public:
     ZNDS_LengthFieldUnpackEx(uint32_t bufLen, uint32_t maxLen, uint32_t lenOffset, uint32_t lenCoding, uint32_t bodyOffset, uint32_t tailBytesstd, std::string frameHeader);
 	~ZNDS_LengthFieldUnpackEx();
 
 	uint32_t buffLen() const override;
 
 	bool unpack(UnpackParams* params) const override;
 
 	bool check(WriteBuffer& buffer) const override;
 
 private:
 	struct Impl;
 	Impl* m_impl;
 };

class CHANNEL_API_EXPORT DH_LengthFieldUnpack : public ChannelUnpack
{
public:
    DH_LengthFieldUnpack(uint32_t bufLen, uint32_t maxLen, uint32_t lenOffset, uint32_t lenBytes, uint32_t lenCoding, uint32_t bodyOffset, uint32_t tailBytes);
    ~DH_LengthFieldUnpack();

    uint32_t buffLen() const override;

    bool unpack(UnpackParams *params) const override;

    bool check(WriteBuffer &buffer) const override;

private:
    struct Impl;
    Impl *m_impl;
};

class CHANNEL_API_EXPORT S1ZNDS_LengthFieldUnpack : public ChannelUnpack
{
public:
    S1ZNDS_LengthFieldUnpack(uint32_t bufLen, uint32_t maxLen, uint8_t head, uint32_t fixLen);
	~S1ZNDS_LengthFieldUnpack();

	uint32_t buffLen() const override;

	bool unpack(UnpackParams* params) const override;

	bool check(WriteBuffer& buffer) const override;

private:
	struct Impl;
	Impl* m_impl;
};

class CHANNEL_API_EXPORT CAN_LengthFieldUnpack : public ChannelUnpack
{
public:
    CAN_LengthFieldUnpack(uint32_t bufLen, uint32_t maxLen,uint32_t lenCoding,std::string frameHeader);
	~CAN_LengthFieldUnpack();

	uint32_t buffLen() const override;

	bool unpack(UnpackParams* params) const override;

	bool check(WriteBuffer& buffer) const override;

private:
	struct Impl;
	Impl* m_impl;
};

class CHANNEL_API_EXPORT ZNDS_BRT_LengthFieldUnpackEx : public ChannelUnpack
{
public:
    ZNDS_BRT_LengthFieldUnpackEx(uint32_t bufLen, uint32_t maxLen, uint32_t lenCoding, std::string frameHeader);
	~ZNDS_BRT_LengthFieldUnpackEx();

	uint32_t buffLen() const override;

	bool unpack(UnpackParams* params) const override;

	bool check(WriteBuffer& buffer) const override;

private:
	struct Impl;
	Impl* m_impl;
};


class CHANNEL_API_EXPORT WDW_Modbus_LengthFieldUnpack : public ChannelUnpack
{
public:
    struct wndUnpackInitParams
    {
        uint8_t  fncCode;        
        uint8_t  fncCodePos;     
        bool     fixLen;         
        uint32_t lenOffset;      
        uint32_t lenBytes;       
        uint32_t fixLenBytes;    
        uint32_t tailBytes;      
    };        

    WDW_Modbus_LengthFieldUnpack(uint32_t bufLen, uint32_t maxLen, std::vector<wndUnpackInitParams> unpackInfo);
	~WDW_Modbus_LengthFieldUnpack();

	uint32_t buffLen() const override;

	bool unpack(UnpackParams* params) const override;

	bool check(WriteBuffer& buffer) const override;

private:
	struct Impl;
	Impl* m_impl;
};


class CHANNEL_API_EXPORT JZ_NC_LengthFieldUnpack : public ChannelUnpack
{
public:
    JZ_NC_LengthFieldUnpack(uint32_t bufLen, uint32_t maxLen, uint32_t bodyOffset, uint32_t lenBytes, uint32_t tailBytes, std::string frameHeader);
	~JZ_NC_LengthFieldUnpack();

	uint32_t buffLen() const override;

	bool unpack(UnpackParams* params) const override;

	bool check(WriteBuffer& buffer) const override;

private:
	struct Impl;
	Impl* m_impl;
};


//南昌ATS
class CHANNEL_API_EXPORT ATS_NC_LengthFieldUnpack : public ChannelUnpack
{
public:
    ATS_NC_LengthFieldUnpack(uint32_t bufLen, uint32_t maxLen);
	~ATS_NC_LengthFieldUnpack();

	uint32_t buffLen() const override;

	bool unpack(UnpackParams* params) const override;

	bool check(WriteBuffer& buffer) const override;

private:
	struct Impl;
	Impl* m_impl;
};

#endif // __CHANNEL_UNPACK_H__
