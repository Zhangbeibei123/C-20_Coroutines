#ifndef  _GETTIMEFILE_H_
#define  _GETTIMEFILE_H_


#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

#include <Windows.h>
#include <atltime.h>
#include <string>


UTILS_API_EXPORT SYSTEMTIME TimetToSystemTime(int32_t t);



UTILS_API_EXPORT int32_t SystemTimeToTimet(const SYSTEMTIME& st);


UTILS_API_EXPORT int32_t FileTimeToTimet(const FILETIME& filttime);

UTILS_API_EXPORT FILETIME TimetFileToTime(int32_t tt);

UTILS_API_EXPORT bool UnixTime(UINT time);


UTILS_API_EXPORT int GetMsTime();

UTILS_API_EXPORT int32_t GetNowTime();

UTILS_API_EXPORT int GetSecTime();

UTILS_API_EXPORT int GetMinTime();

UTILS_API_EXPORT int GetMinTime2(int32_t ttime);

UTILS_API_EXPORT bool UnixTime2000After(UINT time);

UTILS_API_EXPORT void GetNowMSTime(ULONGLONG* wSecond, ULONGLONG* wMilliseconds);

UTILS_API_EXPORT  std::string TransTimetoStr(int32_t ttime);
//
UTILS_API_EXPORT  std::string GetNowTimeStr();

UTILS_API_EXPORT  std::string GetNowDayStr();

UTILS_API_EXPORT int32_t GetTimeFromParam(int year, int month, int day, std::string strhmm /*Ê±·ÖÃë×Ö·û´® Èç:03:12:29*/);

UTILS_API_EXPORT int GetDaysInMonth(int y, int m);

UTILS_API_EXPORT bool GetTimeMonthStartEnd(int32_t ttime, uint32_t& tstart, uint32_t& tend);


UTILS_API_EXPORT bool GetTimeDayStartEnd(int32_t ttime, int32_t& tstart, int32_t& tend);

UTILS_API_EXPORT int GetLoacalMonth();

UTILS_API_EXPORT int32_t Getint32_t(std::string& strlongtime /*2013-02-10*/, std::string& strtime /*10:20:15*/);

UTILS_API_EXPORT int32_t Getint32_t(std::string& sTime);

UTILS_API_EXPORT  std::string GetTimeLStr(int32_t lens);

#endif