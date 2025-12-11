#ifndef __INI_UTILS_H__
#define __INI_UTILS_H__

#include <map>
#include <unordered_map>
#include <vector>
#include <string>
#include <memory>

#include <Windows.h>

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

constexpr int INI_OK = 0;
constexpr int INI_ERR = -1;
constexpr int INI_ERR_FILE_OPEN = -2;
constexpr int INI_ERR_NOT_FIND_SEC = -3;
constexpr int INI_ERR_NOT_FIND_KEY = -4;
constexpr int INI_ERR_OUT_OF_RANGE = -5;

class UTILS_API_EXPORT IniUtils
{
public:
    IniUtils();
    ~IniUtils();

    int load(const std::string &fileName);

    const std::string& fileName();

    int loadBuffer(std::shared_ptr<char[]> buffer);
    //默认参数true为section名增加；和\n    false不增加
    int save(bool flag=true);

    int saveAs(const std::string &fileName, bool flag=true);

    std::map<std::string, std::string> getKeyValues(const std::string &section);

    const std::string &getKeyValue(const std::string &section, const std::string &key) const;

    template <class T>
        requires(std::is_integral_v<T>)
    T getKeyValue(const std::string &section, const std::string &key, const T &defaultVal = {}) const;

    template <class T>
        requires(std::is_integral_v<T>)
    T getKeyValue0x(const std::string &section, const std::string &key, const T &defaultVal = {}) const;

    template <class T>
        requires(std::is_floating_point_v<T>)
    T getKeyValue(const std::string &section, const std::string &key, const T &defaultVal = {}) const;

    const std::string &getKeyComment(const std::string &section, const std::string &key) const;

    int setKeyIndex(const std::string &section, const std::string &key, size_t index);

    int setKeyValue(const std::string &section, const std::string &key, const std::string &value);

    int setKeyComment(const std::string &section, const std::string &key, const std::string &comment);

    int writeKeyValue(const std::string &section, const std::string &key, const std::string &value);

    bool hasKey(const std::string &section, const std::string &key) const;

    void removeKey(const std::string &section, const std::string &key);

    std::vector<std::string> getSections();

    std::vector<std::string> getSectAllKeys(const std::string &section);

    std::string getSectionComment(const std::string &section);

    int setSectionIndex(const std::string &section, size_t nIndex);

    int setSectionComment(const std::string &section, const std::string &comment);

    int writeSection(const std::string &section);

    bool hasSection(const std::string &section);

    void removeSection(const std::string &section);

private:
    std::shared_ptr<char[]> readAll(HANDLE file);

    std::vector<std::string_view> buffer2lines(std::shared_ptr<char[]> buffer);

    bool parse(std::string_view content, std::string_view &key, std::string_view &value, char c = '=');

    bool isComment(std::string_view str);

    void release();

private:
    struct Impl;
    Impl *m_impl;
};

template <class T>
    requires(std::is_integral_v<T>)
inline T IniUtils::getKeyValue(const std::string &section, const std::string &key, const T &defaultVal) const
{
    auto val = getKeyValue(section, key);
    if (val.empty())
    {
        return defaultVal;
    }

    return (T)atoi(val.c_str());
}

template <class T>
    requires(std::is_integral_v<T>)
inline T IniUtils::getKeyValue0x(const std::string &section, const std::string &key, const T &defaultVal) const
{
    auto val = getKeyValue(section, key);
    if (val.empty())
    {
        return defaultVal;
    }

    return (T)strtol(val.c_str(), nullptr, 16);
}

template <class T>
    requires(std::is_floating_point_v<T>)
inline T IniUtils::getKeyValue(const std::string &section, const std::string &key, const T &defaultVal) const
{
    auto val = getKeyValue(section, key);
    if (val.empty())
    {
        return defaultVal;
    }

    return (T)atof(val.c_str());
}

#endif // __INI_UTILS_H__