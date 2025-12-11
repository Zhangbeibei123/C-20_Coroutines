#ifndef __EXP_UTILS_H__
#define __EXP_UTILS_H__

#include <string>
#include <vector>

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

class UTILS_API_EXPORT ExpUtils
{
public:
    static size_t findClosingBracket(const std::string &exp, size_t offset, char open, char close);

    static std::string replaceBracket(const std::string &exp, size_t openIndex, std::vector<std::string> &heaps);

    static std::string replaceBracket(const std::string &exp, std::vector<std::string> &heaps);

    static std::string replacePlaceholder(const std::string &exp, size_t index, std::vector<std::string> &heaps, bool addBracket = true);

    static std::string replacePlaceholder(const std::string &exp, std::vector<std::string> &heaps, bool addBracket = true);
};

#endif // __EXP_UTILS_H__
