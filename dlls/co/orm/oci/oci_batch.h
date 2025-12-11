#ifndef __OCI_BATCH_H__
#define __OCI_BATCH_H__

#include "dllist.h"
#include "orm/orm_traits.h"

#include <string>
#include <string_view>
#include <vector>

#include <stdint.h>
#include <assert.h>

enum OciBatchType
{
    OCI_BATCH_TYPE_INT16_ARRAY,
    OCI_BATCH_TYPE_INT32_ARRAY,
    OCI_BATCH_TYPE_INT64_ARRAY,
    OCI_BATCH_TYPE_UINT16_ARRAY,
    OCI_BATCH_TYPE_UINT32_ARRAY,
    OCI_BATCH_TYPE_UINT64_ARRAY,
    OCI_BATCH_TYPE_FLOAT_ARRAY,
    OCI_BATCH_TYPE_DOUBLE_ARRAY,
    OCI_BATCH_TYPE_TEXT_ARRAY,
    OCI_BATCH_TYPE_RAW_ARRAY,
    OCI_BATCH_TYPE_BLOB_ARRAY,
};

struct OciBatchParam
{
    std::string_view placeholder;

    OciBatchType type;

    uint32_t len;
    void *data;
    uint32_t *size;
};

struct OciBatch
{

    OciBatch(std::string_view sql) : m_sql(sql), m_size(0)
    {
    }

    OciBatch(std::string_view sql, uint32_t size) : m_sql(sql), m_size(size)
    {
    }

    OciBatch(const OciBatch &other) = delete;

    OciBatch(OciBatch &&other) noexcept
        : m_sql(other.m_sql), m_params(std::move(m_params)), m_size(other.m_size)
    {
    }

    OciBatch &operator=(const OciBatch &other) = delete;

    OciBatch &bindSize(uint32_t size)
    {
        m_size = size;
        return *this;
    }

    template <class T>
    OciBatch &bindNumber(std::string_view placeholder, T *val)
    {
        assert(val != nullptr);

        if constexpr (refl::traits::is_signed_integral_v<T>)
        {
            if constexpr (sizeof(T) == 1)
            {
                static_assert(true, "ocilib batch not supoort 8bit int");
            }
            else if constexpr (sizeof(T) == 2)
            {
                m_params.emplace_back(placeholder, OCI_BATCH_TYPE_INT16_ARRAY, 0, val, g_nullLen);
            }
            else if constexpr (sizeof(T) == 4)
            {
                m_params.emplace_back(placeholder, OCI_BATCH_TYPE_INT32_ARRAY, 0, val, g_nullLen);
            }
            else
            {
                m_params.emplace_back(placeholder, OCI_BATCH_TYPE_INT64_ARRAY, 0, val, g_nullLen);
            }
        }
        else if constexpr (refl::traits::is_unsigned_integral_v<T>)
        {
            if constexpr (sizeof(T) == 1)
            {
                static_assert(true, "ocilib batch not supoort 8bit int");
            }
            else if constexpr (sizeof(T) == 2)
            {
                m_params.emplace_back(placeholder, OCI_BATCH_TYPE_UINT16_ARRAY, 0, val, g_nullLen);
            }
            else if constexpr (sizeof(T) == 4)
            {
                m_params.emplace_back(placeholder, OCI_BATCH_TYPE_UINT32_ARRAY, 0, val, g_nullLen);
            }
            else
            {
                m_params.emplace_back(placeholder, OCI_BATCH_TYPE_UINT64_ARRAY, 0, val, g_nullLen);
            }
        }
        else if constexpr (std::is_floating_point_v<T>)
        {
            if constexpr (std::is_same_v<std::remove_cv_t<T>, float>)
            {
                m_params.emplace_back(placeholder, OCI_BATCH_TYPE_FLOAT_ARRAY, 0, val, g_nullLen);
            }
            else
            {
                m_params.emplace_back(placeholder, OCI_BATCH_TYPE_DOUBLE_ARRAY, 0, val, g_nullLen);
            }
        }
        else
        {
            static_assert(true, "ocilib batch not supoort bool");
        }

        return *this;
    }

    template <uint32_t N>
    OciBatch &bindString(std::string_view placeholder, char(*&str)[N])
    {
        assert(str != nullptr);
        m_params.emplace_back(placeholder, OCI_BATCH_TYPE_TEXT_ARRAY, N - 1, str, g_nullLen);

        return *this;
    }

    template <uint32_t N1, uint32_t N2>
    OciBatch &bindString(std::string_view placeholder, char(&str)[N1][N2])
    {
        m_params.emplace_back(placeholder, OCI_BATCH_TYPE_TEXT_ARRAY, N2 - 1, str, g_nullLen);

        return *this;
    }

    OciBatch &bindRaw(std::string_view placeholder, void *data, uint32_t *len, uint32_t size)
    {
        assert(data != nullptr);
        assert(len != nullptr);
        m_params.emplace_back(placeholder, OCI_BATCH_TYPE_RAW_ARRAY, size, data, len);

        return *this;
    }

    OciBatch &bindBlob(std::string_view placeholder, void *data, uint32_t *len)
    {
        assert(data != nullptr);
        assert(len != nullptr);
        m_params.emplace_back(placeholder, OCI_BATCH_TYPE_BLOB_ARRAY, 0, data, len);

        return *this;
    }

    std::string_view sql() const
    {
        return m_sql;
    }

    uint32_t size() const
    {
        return m_size;
    }

    static constexpr uint32_t *g_nullLen = nullptr;
    std::string_view m_sql;
    std::vector<OciBatchParam> m_params;
    uint32_t m_size;
};

#endif // __OCI_BATCH_H__
