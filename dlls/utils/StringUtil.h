#pragma once

#include <string>
#include <vector>
#include <sstream>
#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

template<class T, class V>
T Convert(const V& value)
{
    std::stringstream stream;
    T result;
    stream << value;
    stream >> result;
    return result;
}

class UTILS_API_EXPORT StringUtil
{
private:
    StringUtil() = delete;

public:

    static void trim(std::string& source, const std::string& delims = " \t\r\n", bool left = true, bool right = true);

    static std::string& replaceString(std::string& source, const std::string& replaced, const std::string& newchars, bool bAll = true);

    static void eraseSubString(std::string& source, const std::string& toErase, bool bAll = false);

    static void stringSplit(const std::string& source, std::vector<std::string>& elems, const std::string& delim = "\r\n");

    static bool startsWith(const std::string& source, const std::string& head);

    static bool endsWith(const std::string& source, const std::string& tail);

    static std::string lowerCase(const std::string& source);

    static std::string upperCase(const std::string& source);

    static std::string gbkToUtf8(const std::string& gbk);

    static std::string utf8ToGbk(const std::string& utf8);

    static std::wstring utf8ToUnicode(const std::string& utf8);

    static std::string unicodeToUtf8(const std::wstring& unicode);

    static std::wstring gbkToUnicode(const std::string& gbk);

    static std::string unicodeToGbk(const std::wstring& unicode);

    template<typename ...Args>
    static std::string format(const std::string& data, Args ...args);

    static int hexToInt(const std::string& data);
    static std::string formatTime(uint32_t time, const std::string& format = "%Y/%m/%d¡¡%H:%M:%S");

	static bool StringIsNumber(const std::string& str);

	static bool StringIsFLOAT(const std::string& str);
	static bool StringIsInt(const std::string& str);

};

template<typename ...Args>
inline std::string StringUtil::format(const std::string& data, Args ...args)
{
    auto size = std::snprintf(nullptr, 0, data.c_str(), args ...) + 1;
    if (size <= 0) {
        return std::move("");
    }
    char* buf = new char[size];
    std::snprintf(buf, size, data.c_str(), args ...);
    std::string str(buf);
    delete[] buf;
    return std::move(str);
}
