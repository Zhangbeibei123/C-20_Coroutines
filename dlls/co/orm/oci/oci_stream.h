#ifndef __OCI_STREAM_H__
#define __OCI_STREAM_H__

#include "macro.h"
#include "dllist.h"
#include "orm/orm_traits.h"
#include "orm/orm_result.h"

#include <string>
#include <string_view>
#include <vector>

#include <stdint.h>
#include <assert.h>

#ifdef _OCI_API_EXPORT
#define OCI_API_EXPORT API_EXPORT
#else
#define OCI_API_EXPORT
#endif

enum OciStreamState
{
    OCI_STREAM_STATE_INIT,
    OCI_STREAM_STATE_QUERY,
    OCI_STREAM_STATE_FINISH,
};

enum OciStreamType
{
    OCI_STREAM_TYPE_UNKNOWN,
    OCI_STREAM_TYPE_BOOL,
    OCI_STREAM_TYPE_INT8,
    OCI_STREAM_TYPE_INT16,
    OCI_STREAM_TYPE_INT32,
    OCI_STREAM_TYPE_INT64,
    OCI_STREAM_TYPE_UINT8,
    OCI_STREAM_TYPE_UINT16,
    OCI_STREAM_TYPE_UINT32,
    OCI_STREAM_TYPE_UINT64,
    OCI_STREAM_TYPE_FLOAT,
    OCI_STREAM_TYPE_DOUBLE,
    OCI_STREAM_TYPE_TEXT,
    OCI_STREAM_TYPE_RAW,
    OCI_STREAM_TYPE_BLOB,
};

struct OciStreamParam
{
    OciStreamType type;
    std::string_view placeholder;

    union
    {
        int16_t s16;
        uint16_t u16;
        const void *data;
    };

    uint32_t len;

    template <typename T>
    OciStreamParam(OciStreamType type, std::string_view placeholder, T *data, uint32_t len)
        : type(type), placeholder(std::move(placeholder)), data(data), len(len)
    {
    }

    OciStreamParam(OciStreamType type, std::string_view placeholder, bool val, uint32_t len)
        : type(type), placeholder(std::move(placeholder)), s16(val ? 1 : 0), len(len)
    {
    }

    OciStreamParam(OciStreamType type, std::string_view placeholder, int8_t val, uint32_t len)
        : type(type), placeholder(std::move(placeholder)), s16(val), len(len)
    {
    }

    OciStreamParam(OciStreamType type, std::string_view placeholder, uint8_t val, uint32_t len)
        : type(type), placeholder(std::move(placeholder)), u16(val), len(len)
    {
    }

    OciStreamParam(OciStreamType type, std::string_view placeholder, std::nullptr_t, uint32_t len)
        : type(type), placeholder(std::move(placeholder)), data(nullptr), len(len)
    {
    }
};

struct OciStream
{
    OciStream(std::string_view sql) : m_state(OCI_STREAM_STATE_INIT), m_fetchSize(2000), m_sql(sql), m_stmt(nullptr), m_result(nullptr)
    {
    }

    OciStream(const OciStream &other) = delete;

    OciStream(OciStream &&other) noexcept
        :m_state(other.m_state), m_fetchSize(other.m_fetchSize), m_sql(other.m_sql), m_params(std::move(m_params)), m_stmt(other.m_stmt), m_result(other.m_result), m_lobs(std::move(other.m_lobs)), m_types(std::move(other.m_types))
    {
        other.m_stmt = nullptr;
        other.m_result = nullptr;
    }

    OciStream &operator=(const OciStream &other) = delete;

    OCI_API_EXPORT ~OciStream();

#if __has_include(<concepts>)
    template <class T>
    OciStream &bindNumber(std::string_view placeholder, T *val)
        requires(std::is_arithmetic_v<T>)
#else
    template <class T, typename std::enable_if_t<std::is_arithmetic_v<T>> * = nullptr>
    OciStream &bindNumber(std::string_view placeholder, T *val)
#endif
    {
        if constexpr (refl::traits::is_signed_integral_v<T>)
        {
            if constexpr (sizeof(T) == 1)
            {
                m_params.emplace_back(OCI_STREAM_TYPE_INT8, placeholder, *val, 0);
            }
            else if constexpr (sizeof(T) == 2)
            {
                m_params.emplace_back(OCI_STREAM_TYPE_INT16, placeholder, val, 0);
            }
            else if constexpr (sizeof(T) == 4)
            {
                m_params.emplace_back(OCI_STREAM_TYPE_INT32, placeholder, val, 0);
            }
            else
            {
                m_params.emplace_back(OCI_STREAM_TYPE_INT64, placeholder, val, 0);
            }
        }
        else if constexpr (refl::traits::is_unsigned_integral_v<T>)
        {
            if constexpr (sizeof(T) == 1)
            {
                m_params.emplace_back(OCI_STREAM_TYPE_UINT8, placeholder, *val, 0);
            }
            else if constexpr (sizeof(T) == 2)
            {
                m_params.emplace_back(OCI_STREAM_TYPE_UINT16, placeholder, val, 0);
            }
            else if constexpr (sizeof(T) == 4)
            {
                m_params.emplace_back(OCI_STREAM_TYPE_UINT32, placeholder, val, 0);
            }
            else
            {
                m_params.emplace_back(OCI_STREAM_TYPE_UINT64, placeholder, val, 0);
            }
        }
        else if constexpr (std::is_floating_point_v<T>)
        {
            if constexpr (std::is_same_v<std::remove_cv_t<T>, float>)
            {
                m_params.emplace_back(OCI_STREAM_TYPE_FLOAT, placeholder, val, 0);
            }
            else
            {
                m_params.emplace_back(OCI_STREAM_TYPE_DOUBLE, placeholder, val, 0);
            }
        }
        else
        {
            m_params.emplace_back(OCI_STREAM_TYPE_BOOL, placeholder, *val, 0);
        }

        return *this;
    }

    OciStream &bindString(std::string_view placeholder, const char *str)
    {
        assert(str != nullptr);
        m_params.emplace_back(OCI_STREAM_TYPE_TEXT, placeholder, str, 0);
        return *this;
    }

    OciStream &bindString(std::string_view placeholder, const char *str, uint32_t len)
    {
        assert(str != nullptr && strlen(str) == len);
        m_params.emplace_back(OCI_STREAM_TYPE_TEXT, placeholder, str, len);
        return *this;
    }

    OciStream &bindString(std::string_view placeholder, const std::string &str)
    {
        m_params.emplace_back(OCI_STREAM_TYPE_TEXT, placeholder, str.c_str(), (uint32_t)str.size());
        return *this;
    }

    OciStream &bindRaw(std::string_view placeholder, const void *data, uint32_t len)
    {
        assert(data != nullptr && len > 0);
        m_params.emplace_back(OCI_STREAM_TYPE_RAW, placeholder, data, len);
        return *this;
    }

    template <class T, uint32_t N>
    OciStream &bindRaw(std::string_view placeholder, T(&val)[N])
    {
        m_params.emplace_back(OCI_STREAM_TYPE_RAW, placeholder, val, (uint32_t)(N * sizeof(T)));
        return *this;
    }

    template <class T>
    OciStream &bindRaw(std::string_view placeholder, std::vector<T> &vals)
        requires(std::is_arithmetic_v<T>)
    {
        m_params.emplace_back(OCI_STREAM_TYPE_RAW, placeholder, vals.data(), (uint32_t)(vals.size() * sizeof(T)));
        return *this;
    }

    template <class T>
    OciStream &bindBlob(std::string_view placeholder, std::vector<T> &vals)
    {
        m_params.emplace_back(OCI_STREAM_TYPE_BLOB, placeholder, vals.data(), (uint32_t)(vals.size() * sizeof(T)));
        return *this;
    }

    OciStream &bindBlob(std::string_view placeholder, const void *data, uint32_t len)
    {
        assert(data != nullptr && len > 0);
        m_params.emplace_back(OCI_STREAM_TYPE_BLOB, placeholder, data, len);
        return *this;
    }

    std::string_view sql() const
    {
        return m_sql;
    }

    uint32_t fetchSize() const
    {
        return m_fetchSize;
    }

    void setFetchSize(uint32_t fetchSize)
    {
        m_fetchSize = fetchSize;
    }

    OciStreamState m_state;
    uint32_t m_fetchSize;

    std::string_view m_sql;
    std::vector<OciStreamParam> m_params;

    struct OCI_Statement *m_stmt;
    struct OCI_Resultset *m_result;
    std::vector<struct OCI_Lob *> m_lobs;
    std::vector<OrmResultType> m_types;
};

#endif // __OCI_STREAM_H__
