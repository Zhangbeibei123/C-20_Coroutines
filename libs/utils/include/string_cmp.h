#ifndef __STRINGCMP_H__
#define __STRINGCMP_H__

#include <cassert>
#include <functional>
#include <string>
#include <sstream>
#include <numeric>
#include <algorithm>
#include <cctype>

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

UTILS_API_EXPORT bool alphanum_isdigit(char c);

UTILS_API_EXPORT int alphanum_impl(const char *l, const char *r);

inline int alphanum_comp(const std::string &l, const std::string &r)
{
    return alphanum_impl(l.c_str(), r.c_str());
}

inline int alphanum_comp(const char *l, const char *r)
{
    return alphanum_impl(l, r);
}

inline int alphanum_comp(const std::string &l, const char *r)
{
    return alphanum_impl(l.c_str(), r);
}

inline int alphanum_comp(const char *l, const std::string &r)
{
    return alphanum_impl(l, r.c_str());
}

template <class Ty>
struct alphanum_less
{
    bool operator()(const Ty &left, const Ty &right) const
    {
        return alphanum_comp(left, right) < 0;
    }
};

struct icmp_less
{
    bool operator()(const std::string &left, const std::string &right) const
    {
        return _stricmp(left.c_str(), right.c_str()) < 0;
    }
};

#include <map>
#include <set>

template <class Key, class Value>
using AlphaMap = std::map<Key, Value, alphanum_less<Key>>;

template <class Value>
using AlphaSet = std::set<Value, alphanum_less<Value>>;

#endif // __STRINGCMP_H__