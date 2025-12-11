#pragma once

#include <cstdint>
#include <string>

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

namespace encode_helper {

	UTILS_API_EXPORT std::wstring Utf82Unicode(uint32_t code, const std::string& utf8String);
	UTILS_API_EXPORT std::string  Unicode2Utf8(uint32_t code, const std::wstring& unicodeString);
}