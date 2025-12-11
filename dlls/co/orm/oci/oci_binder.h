#ifndef __OCI_BINDER_H__
#define __OCI_BINDER_H__

#include "dllist.h"
#include "orm/orm_traits.h"

#include <string>
#include <string_view>
#include <vector>

#include <stdint.h>
#include <assert.h>

enum OciBinderMode
{
    OCI_BINDER_MODE_READ,
    OCI_BINDER_MODE_WRITE,
};

enum OciBinderType
{
    OCI_BINDER_TYPE_UNKNOWN,
    OCI_BINDER_TYPE_BOOL,
    OCI_BINDER_TYPE_INT8,
    OCI_BINDER_TYPE_INT16,
    OCI_BINDER_TYPE_INT32,
    OCI_BINDER_TYPE_INT64,
    OCI_BINDER_TYPE_UINT8,
    OCI_BINDER_TYPE_UINT16,
    OCI_BINDER_TYPE_UINT32,
    OCI_BINDER_TYPE_UINT64,
    OCI_BINDER_TYPE_FLOAT,
    OCI_BINDER_TYPE_DOUBLE,
    OCI_BINDER_TYPE_TEXT,
    OCI_BINDER_TYPE_RAW,
    OCI_BINDER_TYPE_BLOB,
};

struct OciBinderParam
{
    std::string_view placeholder;

    OciBinderType type;

    uint32_t len;
    union
    {
        int16_t s16;
        uint16_t u16;
        const void *data;
    };

    template <typename T>
    OciBinderParam(std::string_view placeholder, OciBinderType type, uint32_t len, T *data)
        : placeholder(std::move(placeholder)), type(type), len(len), data(data)
    {
    }

    OciBinderParam(std::string_view placeholder, OciBinderType type, uint32_t len, bool val)
        : placeholder(std::move(placeholder)), type(type), len(len), s16(val ? 1 : 0)
    {
    }

    OciBinderParam(std::string_view placeholder, OciBinderType type, uint32_t len, int8_t val)
        : placeholder(std::move(placeholder)), type(type), len(len), s16(val)
    {
    }

    OciBinderParam(std::string_view placeholder, OciBinderType type, uint32_t len, uint8_t val)
        : placeholder(std::move(placeholder)), type(type), len(len), u16(val)
    {
    }

    OciBinderParam(std::string_view placeholder, OciBinderType type, uint32_t len, std::nullptr_t)
        : placeholder(std::move(placeholder)), type(type), len(len), data(nullptr)
    {
    }
};

struct OciBinderColl
{
    std::string_view placeholder;
    std::string_view collName;

    OciBinderType type;

    uint32_t size;
    const void *data;
};

struct OciBinder
{
    OciBinder(OciBinderMode mode, std::string_view sql) : m_mode(mode), m_sql(sql)
    {
    }

    OciBinder(const OciBinder &other) = delete;

    OciBinder(OciBinder &&other) noexcept
        : m_mode(other.m_mode), m_sql(other.m_sql), m_params(std::move(m_params))
    {
    }

    OciBinder &operator=(const OciBinder &other) = delete;

#if __has_include(<concepts>)
    template <class T>
    OciBinder &bindNumber(std::string_view placeholder, T *val)
        requires(std::is_arithmetic_v<T>)
#else
    template <class T, typename std::enable_if_t<std::is_arithmetic_v<T>> * = nullptr>
    OciBinder &bindNumber(std::string_view placeholder, T *val)
#endif
    {
        if constexpr (refl::traits::is_signed_integral_v<T>)
        {
            if constexpr (sizeof(T) == 1)
            {
                m_params.emplace_back(placeholder, OCI_BINDER_TYPE_INT8, 0, *val);
            }
            else if constexpr (sizeof(T) == 2)
            {
                m_params.emplace_back(placeholder,OCI_BINDER_TYPE_INT16,  0, val);
            }
            else if constexpr (sizeof(T) == 4)
            {
                m_params.emplace_back(placeholder, OCI_BINDER_TYPE_INT32, 0, val);
            }
            else
            {
                m_params.emplace_back(placeholder, OCI_BINDER_TYPE_INT64, 0, val);
            }
        }
        else if constexpr (refl::traits::is_unsigned_integral_v<T>)
        {
            if constexpr (sizeof(T) == 1)
            {
                m_params.emplace_back(placeholder, OCI_BINDER_TYPE_UINT8, 0, *val);
            }
            else if constexpr (sizeof(T) == 2)
            {
                m_params.emplace_back(placeholder, OCI_BINDER_TYPE_UINT16, 0, val);
            }
            else if constexpr (sizeof(T) == 4)
            {
                m_params.emplace_back(placeholder, OCI_BINDER_TYPE_UINT32, 0, val);
            }
            else
            {
                m_params.emplace_back(placeholder, OCI_BINDER_TYPE_UINT64, 0, val);
            }
        }
        else if constexpr (std::is_floating_point_v<T>)
        {
            if constexpr (std::is_same_v<std::remove_cv_t<T>, float>)
            {
                m_params.emplace_back(placeholder,OCI_BINDER_TYPE_FLOAT,  0, val);
            }
            else
            {
                m_params.emplace_back(placeholder, OCI_BINDER_TYPE_DOUBLE, 0, val);
            }
        }
        else
        {
            m_params.emplace_back(placeholder, OCI_BINDER_TYPE_BOOL, 0, *val);
        }

        return *this;
    }

    OciBinder &bindString(std::string_view placeholder, const char *str)
    {
        assert(str != nullptr);
        m_params.emplace_back(placeholder, OCI_BINDER_TYPE_TEXT, 0, str);
        return *this;
    }

    OciBinder &bindString(std::string_view placeholder, const char *str, uint32_t len)
    {
        assert(str != nullptr && strlen(str) == len);
        m_params.emplace_back(placeholder, OCI_BINDER_TYPE_TEXT, len, str);
        return *this;
    }

    OciBinder &bindString(std::string_view placeholder, const std::string &str)
    {
        m_params.emplace_back(placeholder, OCI_BINDER_TYPE_TEXT, (uint32_t)str.size(), str.c_str());
        return *this;
    }

    OciBinder &bindRaw(std::string_view placeholder, const void *data, uint32_t len)
    {
        assert(data != nullptr && len > 0);
        m_params.emplace_back(placeholder, OCI_BINDER_TYPE_RAW, len, data);
        return *this;
    }

    template <class T, uint32_t N>
    OciBinder &bindRaw(std::string_view placeholder, T(&val)[N])
    {
        m_params.emplace_back(placeholder, OCI_BINDER_TYPE_RAW, (uint32_t)(N * sizeof(T)), val);
        return *this;
    }

    template <class T>
    OciBinder &bindRaw(std::string_view placeholder, std::vector<T> &vals)
        requires(std::is_arithmetic_v<T>)
    {
        m_params.emplace_back(placeholder, OCI_BINDER_TYPE_RAW, (uint32_t)(vals.size() * sizeof(T)), vals.data());
        return *this;
    }

    template <class T>
    OciBinder &bindBlob(std::string_view placeholder, std::vector<T> &vals)
    {
        m_params.emplace_back(placeholder, OCI_BINDER_TYPE_BLOB, (uint32_t)(vals.size() * sizeof(T)), vals.data());
        return *this;
    }

    OciBinder &bindBlob(std::string_view placeholder, const void *data, uint32_t len)
    {
        assert(data != nullptr && len > 0);
        m_params.emplace_back(placeholder, OCI_BINDER_TYPE_BLOB, len, data);
        return *this;
    }

#if __has_include(<concepts>)
    template <class T>
    OciBinder &bindColl(std::string_view placeholder, std::string_view collName, std::vector<T> &vals)
        requires(std::is_arithmetic_v<T>)
#else
    template <class T, typename std::enable_if_t<std::is_arithmetic_v<T>> * = nullptr>
    OciBinder &bindColl(std::string_view placeholder, std::string_view collName, std::vector<T> &vals)
#endif
    {
        if constexpr (refl::traits::is_signed_integral_v<T>)
        {
            if constexpr (sizeof(T) == 1)
            {
                m_colls.emplace_back(placeholder, collName, OCI_BINDER_TYPE_INT8, (uint32_t)vals.size(), vals.data());
            }
            else if constexpr (sizeof(T) == 2)
            {
                m_colls.emplace_back(placeholder, collName,OCI_BINDER_TYPE_INT16,  (uint32_t)vals.size(), vals.data());
            }
            else if constexpr (sizeof(T) == 4)
            {
                m_colls.emplace_back(placeholder, collName, OCI_BINDER_TYPE_INT32, (uint32_t)vals.size(), vals.data());
            }
            else
            {
                m_colls.emplace_back(placeholder, collName, OCI_BINDER_TYPE_INT64, (uint32_t)vals.size(), vals.data());
            }
        }
        else if constexpr (refl::traits::is_unsigned_integral_v<T>)
        {
            if constexpr (sizeof(T) == 1)
            {
                m_colls.emplace_back(placeholder, collName, OCI_BINDER_TYPE_UINT8, (uint32_t)vals.size(), vals.data());
            }
            else if constexpr (sizeof(T) == 2)
            {
                m_colls.emplace_back(placeholder, collName, OCI_BINDER_TYPE_UINT16, (uint32_t)vals.size(), vals.data());
            }
            else if constexpr (sizeof(T) == 4)
            {
                m_colls.emplace_back(placeholder, collName, OCI_BINDER_TYPE_UINT32, (uint32_t)vals.size(), vals.data());
            }
            else
            {
                m_colls.emplace_back(placeholder, collName, OCI_BINDER_TYPE_UINT64, (uint32_t)vals.size(), vals.data());
            }
        }
        else if constexpr (std::is_floating_point_v<T>)
        {
            if constexpr (std::is_same_v<std::remove_cv_t<T>, float>)
            {
                m_colls.emplace_back(placeholder, collName, OCI_BINDER_TYPE_FLOAT, (uint32_t)vals.size(), vals.data());
            }
            else
            {
                m_colls.emplace_back(placeholder, collName, OCI_BINDER_TYPE_DOUBLE, (uint32_t)vals.size(), vals.data());
            }
        }
        else
        {
            m_colls.emplace_back(placeholder, collName, OCI_BINDER_TYPE_BOOL, (uint32_t)vals.size(), vals.data());
        }

        return *this;
    }

    OciBinder &bindColl(std::string_view placeholder, std::string_view collName, std::vector<std::string> &vals)
    {
        m_colls.emplace_back(placeholder, collName, OCI_BINDER_TYPE_TEXT, (uint32_t)vals.size(), vals.data());
        return *this;
    }

    OciBinderMode mode() const
    {
        return m_mode;
    }

    std::string_view sql() const
    {
        return m_sql;
    }

    OciBinderMode m_mode;
    std::string_view m_sql;
    std::vector<OciBinderParam> m_params;
    std::vector<OciBinderColl> m_colls;
};

#endif // __OCI_BINDER_H__
