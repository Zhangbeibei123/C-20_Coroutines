#ifndef __YUTIMESTAMP_H__
#define __YUTIMESTAMP_H__

#include "macro.h"
#include <string>
#include <chrono>

#ifdef _LOG_API_EXPORT
#define LOG_API_EXPORT API_EXPORT
#else
#define LOG_API_EXPORT
#endif

constexpr int64_t SEC_PER_DAY = 24 * 60 * 60;
constexpr int64_t SEC_PER_ZONE = 8 * 60 * 60;

constexpr int64_t MSEC_PER_SEC = 1000;
constexpr int64_t MSEC_PER_MIN = 1000 * 60;
constexpr int64_t MSEC_PER_DAY = 1000 * 24 * 60 * 60;
constexpr int64_t MSEC_PER_ZONE = 1000 * 8 * 60 * 60;

class LOG_API_EXPORT YUTimestamp
{
    using clock = std::chrono::system_clock;
    using unit = std::chrono::milliseconds;

public:
    static YUTimestamp now()
    {
        return YUTimestamp(std::chrono::duration_cast<unit>(clock::now().time_since_epoch()).count());
    }

    static YUTimestamp parse(const std::string &fmt);

public:
    YUTimestamp() : m_timestamp(0) {}

    YUTimestamp(int64_t timestamp) : m_timestamp(timestamp) {}

    std::string format() const;

    size_t format2buf(char *buf) const;

    std::string formatYYMMDD() const;

    std::string formatYYMMDDHHMM() const;

    int64_t daySec() const
    {
        return day() * SEC_PER_DAY - SEC_PER_ZONE;
    }

    int64_t day() const
    {
        return (m_timestamp + MSEC_PER_ZONE) / MSEC_PER_DAY;
    }

    int64_t minute() const
    {
        return (m_timestamp + MSEC_PER_ZONE) / MSEC_PER_MIN;
    }

    int64_t s() const
    {
        return m_timestamp / MSEC_PER_SEC;
    }

    int64_t ms() const
    {
        return m_timestamp % MSEC_PER_SEC;
    }

    int64_t timestamp() const
    {
        return m_timestamp;
    }

    bool operator<(const YUTimestamp &timestamp) const
    {
        return m_timestamp < timestamp.m_timestamp;
    }

    bool operator>(const YUTimestamp &timestamp) const
    {
        return m_timestamp > timestamp.m_timestamp;
    }

    bool operator<=(const YUTimestamp &timestamp) const
    {
        return m_timestamp <= timestamp.m_timestamp;
    }

    bool operator>=(const YUTimestamp &timestamp) const
    {
        return m_timestamp >= timestamp.m_timestamp;
    }

    bool operator==(const YUTimestamp &timestamp) const
    {
        return m_timestamp == timestamp.m_timestamp;
    }

private:
    int64_t m_timestamp;
};

#endif // __YUTIMESTAMP_H__
