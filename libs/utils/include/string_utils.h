#ifndef __STRING_UTILS_H__
#define __STRING_UTILS_H__

#include <time.h>
#include <stdarg.h>

#include <string>
#include <vector>
#include <algorithm>
#include <iostream>
#include <list>

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

class UTILS_API_EXPORT StringUtils
{
public:
    static void trimLeft(std::string &str, char c = ' ');

    static void trimRight(std::string &str, char c = ' ');

    static void trim(std::string &str);

    static void trimLeft(std::string_view &str, char c = ' ');

    static void trimRight(std::string_view &str, char c = ' ');

    static void trim(std::string_view &str);

    static std::vector<std::string> split(const std::string &str, const std::string &gap = ",", bool skipEmptyPart = true);

    static std::vector<std::string_view> split(std::string_view str, const std::string &gap = ",", bool skipEmptyPart = true);

    static bool startWith(const std::string &dest, const std::string &sample);

    static bool endWith(const std::string &str, const std::string &suffix);

    static std::vector<uint16_t> toArrayCode(const std::string &str);

    static bool toKeyValue(const std::string &str, std::vector<uint16_t> &keys, std::vector<uint16_t> &values);

    static std::string time2format(time_t time);

    static std::string time2format(time_t time, uint16_t ms);

    static time_t toTime(const std::string &str);

    static bool isNumber(const std::string &str);

    static bool isFloat(const std::string &str);

    static bool IsHex(const std::string& str);

    static bool isInt(const std::string &str);

    static std::string join(const std::vector<float> &floats);

    static std::string join(const std::vector<time_t> &times);

    static std::string join(const std::vector<uint16_t> &codes);

    static std::string join(const std::vector<uint32_t>& codes);

    static std::string join(const std::vector<uint8_t> &codes);

    static std::string join(const std::vector<uint64_t> &codes);

    static std::string join(const std::vector<std::string>& vecStr, const std::string& gap = ",");

    static std::string longToHex(long Value);


    static int stringToUInt16s(char* src, const char* sep, std::vector<uint16_t>& vUInt16s);
    static int stringToInts(char* src, const char* sep, std::vector<int>& vInts);
    static int strToInts(char* src, char* sep, std::list<int>& vInts);

    static int hexStringToInt(const char* HexadecimalNum);

    //字符串形式十六进制转字符格式 例 "EFEF"
    static std::string hexTostring(const std::string& str);

    static std::string charArrayTostring(const char str[],uint32_t size,char endFlag);
    static void stringSplit(const std::string& source, std::vector<std::string>& elems, const std::string& delim);
    static void eraseSubString(std::string& source, const std::string& toErase, bool bAll = true);
        
    static int formatStrVals(char* strAllVals, char SepChar, const char* Format, ...);
    static int formatStrVals(std::string &strAllVals, char SepChar, const char* Format, ...);

    static int stoi(const char* pstr, int idefValue = 0);
    static int stoi(const std::string &str, int idefValue = 0);

    static float stof(const std::string& str, float idefValue = 0);
    

    static unsigned long stoul(const char* pstr, unsigned long ndefValue = 0);
    static unsigned long stoul(const std::string& str, unsigned long ndefValue = 0);

    static const std::vector<std::string> getMakeupZmTable();

    static std::string leftStr(const std::string& source, const std::string& gap);

    static std::string rightStr(const std::string& source, const std::string& gap);
private:
    static int strscanf(char* Buf, char SepChar, char* Format, va_list marker);


};

#endif // __STRING_UTILS_H__
