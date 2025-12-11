#ifndef __SQLITE_BINDER_H__
#define __SQLITE_BINDER_H__

#include "orm/orm_traits.h"

#include <stdint.h>
#include <string>
#include <vector>

#include <assert.h>

enum SqliteBinderMode
{
    SQLITE_BINDER_MODE_READ,
    SQLITE_BINDER_MODE_WRITE,
};

enum SqliteBinderType
{
    SQLITE_BINDER_TYPE_UNKNOWN,
    SQLITE_BINDER_TYPE_BOOL,
    SQLITE_BINDER_TYPE_INT8,
    SQLITE_BINDER_TYPE_INT16,
    SQLITE_BINDER_TYPE_INT32,
    SQLITE_BINDER_TYPE_INT64,
    SQLITE_BINDER_TYPE_UINT8,
    SQLITE_BINDER_TYPE_UINT16,
    SQLITE_BINDER_TYPE_UINT32,
    SQLITE_BINDER_TYPE_UINT64,
    SQLITE_BINDER_TYPE_FLOAT,
    SQLITE_BINDER_TYPE_DOUBLE,
    SQLITE_BINDER_TYPE_TEXT,
    SQLITE_BINDER_TYPE_TEXT_ARRAY,
    SQLITE_BINDER_TYPE_BLOB,
    SQLITE_BINDER_TYPE_NULL,
};

struct SqliteBinderParam
{
    SqliteBinderType type;

    uint32_t len;
    union
    {
        bool b;
        int8_t s8;
        int16_t s16;
        int32_t s32;
        int64_t s64;
        uint8_t u8;
        uint16_t u16;
        uint32_t u32;
        uint64_t u64;
        float f;
        double d;
        const void *data;
    };
};

class SqliteBinder
{
    friend class SqliteConn;

public:
    SqliteBinder(SqliteBinderMode mode, std::string sql)
        : m_mode(mode), m_sql(std::move(sql)), m_limit(0), m_offset(0)
    {
    }

    SqliteBinder(const SqliteBinder &other) = delete;

    SqliteBinder(SqliteBinder &&other) noexcept
        : m_mode(other.m_mode), m_sql(std::move(other.m_sql)),
        m_params(std::move(m_params)), m_cond(std::move(other.m_cond)),
        m_limit(other.m_limit), m_offset(other.m_offset)
    {
    }

    SqliteBinder &operator=(const SqliteBinder &other) = delete;

    SqliteBinder &operator+(const std::string &addSql)
    {
        m_sql += addSql;
        return *this;
    }

    SqliteBinder &operator+(const char *str)
    {
        m_sql += str;
        return *this;
    }

    SqliteBinder &bind(SqliteBinderParam param)
    {
        m_params.emplace_back(param);
        return *this;
    }

    SqliteBinder &operator<<(SqliteBinderParam param)
    {
        m_params.emplace_back(param);
        return *this;
    }

    SqliteBinder &operator<<(bool val)
    {
        SqliteBinderParam param;
        param.type = SQLITE_BINDER_TYPE_BOOL;
        param.b = val;

        m_params.emplace_back(std::move(param));
        return *this;
    }

#if __has_include(<concepts>)
    template <class T>
    SqliteBinder &operator<<(T val)
        requires(refl::traits::is_signed_integral_v<T>)
#else
    template <class T, typename std::enable_if_t<refl::traits::is_signed_integral_v<T>> * = nullptr>
    SqliteBinder &operator<<(T val)
#endif
    {
        SqliteBinderParam param;

        if constexpr (sizeof(T) == 1)
        {
            param.type = SQLITE_BINDER_TYPE_INT8;
            param.s8 = val;
        }
        else if constexpr (sizeof(T) == 2)
        {
            param.type = SQLITE_BINDER_TYPE_INT16;
            param.s16 = val;
        }
        else if constexpr (sizeof(T) == 4)
        {
            param.type = SQLITE_BINDER_TYPE_INT32;
            param.s32 = val;
        }
        else
        {
            param.type = SQLITE_BINDER_TYPE_INT64;
            param.s64 = val;
        }

        m_params.emplace_back(std::move(param));
        return *this;
    }

#if __has_include(<concepts>)
    template <class T>
    SqliteBinder &operator<<(T val)
        requires(refl::traits::is_unsigned_integral_v<T>)
#else
    template <class T, typename std::enable_if_t<refl::traits::is_unsigned_integral_v<T>> * = nullptr>
    SqliteBinder &operator<<(T val)
#endif
    {
        SqliteBinderParam param;

        if constexpr (sizeof(T) == 1)
        {
            param.type = SQLITE_BINDER_TYPE_UINT8;
            param.u8 = val;
        }
        else if constexpr (sizeof(T) == 2)
        {
            param.type = SQLITE_BINDER_TYPE_UINT16;
            param.u16 = val;
        }
        else if constexpr (sizeof(T) == 4)
        {
            param.type = SQLITE_BINDER_TYPE_UINT32;
            param.u32 = val;
        }
        else
        {
            param.type = SQLITE_BINDER_TYPE_UINT64;
            param.u64 = val;
        }

        m_params.emplace_back(std::move(param));
        return *this;
    }

#if __has_include(<concepts>)
    template <class T>
    SqliteBinder &operator<<(T val)
        requires(std::is_floating_point_v<T>)
#else
    template <class T, typename std::enable_if_t<std::is_floating_point_v<T>> * = nullptr>
    SqliteBinder &operator<<(T val)
#endif
    {
        SqliteBinderParam param;
        if constexpr (std::is_same_v<std::remove_cv_t<T>, float>)
        {
            param.type = SQLITE_BINDER_TYPE_FLOAT;
            param.f = val;
        }
        else
        {
            param.type = SQLITE_BINDER_TYPE_DOUBLE;
            param.d = val;
        }

        m_params.emplace_back(std::move(param));
        return *this;
    }

#if __has_include(<concepts>)
    template < uint32_t N, class T>
    SqliteBinder &operator<<(T(&val)[N])
        requires(std::is_arithmetic_v<T>)
#else
    template <uint32_t N, class T, typename std::enable_if_t<std::is_arithmetic_v<T>> * = nullptr>
    SqliteBinder &operator<<(T(&val)[N])
#endif
    {
        SqliteBinderParam param;
        param.type = SQLITE_BINDER_TYPE_BLOB;
        param.data = val;
        param.len = (uint32_t)sizeof(T) * N;

        m_params.emplace_back(std::move(param));
        return *this;
    }

#if __has_include(<concepts>)
    template<class T>
    SqliteBinder &operator<<(const std::vector<T> &bytes)
        requires(std::is_arithmetic_v<T>)
#else
    template<class T, typename std::enable_if_t<std::is_arithmetic_v<T>> * = nullptr>
    SqliteBinder &operator<<(const std::vector<T> &bytes)
#endif
    {
        SqliteBinderParam param;
        param.type = SQLITE_BINDER_TYPE_BLOB;
        param.data = bytes.data();
        param.len = (uint32_t)bytes.size() * sizeof(T);

        m_params.emplace_back(std::move(param));
        return *this;
    }

    template <uint32_t N>
    SqliteBinder &operator<<(char(*val)[N])
    {
        SqliteBinderParam param;
        param.type = SQLITE_BINDER_TYPE_TEXT;
        param.data = val;
        param.len = (uint32_t)sizeof(char) * N;

        m_params.emplace_back(std::move(param));
        return *this;
    }

    SqliteBinder &operator<<(const char *val)
    {
        SqliteBinderParam param;
        param.type = SQLITE_BINDER_TYPE_TEXT;
        param.data = val;
        param.len = (uint32_t)strlen(val);

        m_params.emplace_back(std::move(param));
        return *this;
    }

    SqliteBinder &operator<<(const std::string &val)
    {
        SqliteBinderParam param;
        param.type = SQLITE_BINDER_TYPE_TEXT;
        param.data = val.c_str();
        param.len = (uint32_t)val.size();

        m_params.emplace_back(std::move(param));
        return *this;
    }

    SqliteBinder &operator<<(const std::vector<std::string> &strings)
    {
        SqliteBinderParam param;
        param.type = SQLITE_BINDER_TYPE_TEXT_ARRAY;
        param.data = &strings;
        param.len = (uint32_t)strings.size();

        m_params.emplace_back(std::move(param));
        return *this;
    }

#if __has_include(<concepts>)
    template<class T>
    SqliteBinder &operator<<(const T &val)
        requires(refl::traits::is_trivially_class_v<T>)
#else
    template<class T, typename std::enable_if_t<refl::traits::is_trivially_class_v<T>> * = nullptr>
    SqliteBinder &operator<<(const T &val)
#endif

    {
        SqliteBinderParam param;
        param.type = SQLITE_BINDER_TYPE_BLOB;
        param.data = &val;
        param.len = sizeof(T);

        m_params.emplace_back(std::move(param));
        return *this;
    }

    SqliteBinder &operator<<(std::nullptr_t)
    {
        SqliteBinderParam param;
        param.type = SQLITE_BINDER_TYPE_NULL;

        m_params.emplace_back(std::move(param));
        return *this;
    }

    SqliteBinder &where(const std::string &str)
    {
        m_cond = str;
        return *this;
    }

    SqliteBinder &where(std::string &&str)
    {
        m_cond = std::move(str);
        return *this;
    }

    SqliteBinder &where(const char *str)
    {
        m_cond = str;
        return *this;
    }

    SqliteBinder &limit(size_t size)
    {
        m_limit = size;
        return *this;
    }

    SqliteBinder &offset(size_t off)
    {
        m_offset = off;
        return *this;
    }

    SqliteBinder &orderby(const std::string &val)
    {
        m_orderby = val;
        return *this;
    }

    SqliteBinder &orderby(std::string &&val)
    {
        m_orderby = std::move(val);
        return *this;
    }

    SqliteBinderMode mode() const
    {
        return m_mode;
    }

    const std::string &sql() const
    {
        return m_sql;
    }

private:
    SqliteBinderMode m_mode;
    std::string m_sql;
    std::string m_cond;
    std::string m_orderby;
    std::vector<SqliteBinderParam> m_params;
    size_t m_limit;
    size_t m_offset;
};

#endif // __SQLITE_BINDER_H__
