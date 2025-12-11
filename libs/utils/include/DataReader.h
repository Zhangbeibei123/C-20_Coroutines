#ifndef __DATA_READER_H__
#define __DATA_READER_H__
#include <type_traits>
#include <vector>
#include "reflection/reflection.h"

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

class UTILS_API_EXPORT DataReader
{
public:
	
	DataReader(const char* buff, size_t len);
	~DataReader();

	DataReader(const DataReader&) = delete;
	DataReader& operator=(const DataReader&) = delete;
public:
	bool Skip(size_t len);
	void ResetRead();

	size_t GetTotalLen();
	size_t GetReadLen();
	size_t GetResidueLen();
	const char* GetResidueData();

	bool Read(void* dst, size_t len);

	template<typename LenType>
		requires (std::is_integral_v<LenType> && !std::is_same_v<LenType, bool>)
	bool Read(std::string& str)
	{
		LenType len = 0;
		if (!Read(&len, sizeof(LenType)))
		{
			return false;
		}

		str.resize(len);
		return Read(str.data(), len);
	}

	template<typename... T>
		requires(std::conjunction<std::is_arithmetic<T>...>::value)
	bool Read(T&... val)
	{
		constexpr size_t len = (... + sizeof(T));
		if (len + read_len_ > total_len_)
		{
			return false;
		}

		((val = *(T*)(buff_ + read_len_), read_len_ += sizeof(val)), ...);

		return true;
	}

	template<typename T>
		requires (std::is_standard_layout_v<T>)
	bool ReadByMemcpy(T& val)
	{
		constexpr size_t len = sizeof(T);
		if (len + read_len_ > total_len_)
		{
			return false;
		}

		memcpy_s(&val, len, buff_ + read_len_, len);
		read_len_ += len;

		return true;
	}

	template<typename T>
		requires (std::is_standard_layout_v<T>)
	bool ReadByMemcpy(size_t elementCount, std::vector<T>& val)
	{
		size_t len = sizeof(T) * elementCount;
		if (len + read_len_ > total_len_)
		{
			return false;
		}

		val.resize(elementCount);
		memcpy_s(val.data(), len, buff_ + read_len_, len);
		read_len_ += len;

		return true;
	}

	template<typename ElementCountType, typename T>
		requires (std::is_standard_layout_v<T>)
	bool ReadByMemcpy(std::vector<T>& val)
	{
		ElementCountType elementCount = 0;
		if (!Read(&elementCount, sizeof(ElementCountType)))
		{
			return false;
		}

		size_t len = sizeof(T) * elementCount;
		if (len + read_len_ > total_len_)
		{
			return false;
		}

		val.resize(elementCount);
		memcpy_s(val.data(), len, buff_ + read_len_, len);
		read_len_ += len;

		return true;
	}

private:
	const char* buff_; 
	size_t total_len_; 
	size_t read_len_ = 0;
};

#endif // __DATA_READER_H__
