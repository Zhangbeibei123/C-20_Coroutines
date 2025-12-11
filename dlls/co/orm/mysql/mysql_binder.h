#ifndef __MYSQL_BINDER_H__
#define __MYSQL_BINDER_H__

#include "dllist.h"
#include "orm/orm_traits.h"
#include "orm/orm_transform.h"

#include <string>
#include <string_view>
#include <vector>

#include <stdint.h>
#include <assert.h>

enum MysqlBinderMode
{
    MYSQL_BINDER_MODE_READ,
    MYSQL_BINDER_MODE_WRITE,
};

enum MysqlBinderType
{
    MYSQL_BINDER_TYPE_UNKNOWN,
    MYSQL_BINDER_TYPE_BOOL,
    MYSQL_BINDER_TYPE_INT8,
    MYSQL_BINDER_TYPE_INT16,
    MYSQL_BINDER_TYPE_INT32,
    MYSQL_BINDER_TYPE_INT64,
    MYSQL_BINDER_TYPE_UINT8,
    MYSQL_BINDER_TYPE_UINT16,
    MYSQL_BINDER_TYPE_UINT32,
    MYSQL_BINDER_TYPE_UINT64,
    MYSQL_BINDER_TYPE_FLOAT,
    MYSQL_BINDER_TYPE_DOUBLE,
    MYSQL_BINDER_TYPE_TEXT,
    MYSQL_BINDER_TYPE_BLOB,
};

struct MysqlBinderParam
{
    MysqlBinderType type;
    unsigned long len;
    const void *data;
};

// 存储需要连接池执行的sql语句
// select * from xx;
class MysqlBinder
{
    friend class MysqlConn;

public:
    MysqlBinder(MysqlBinderMode mode, std::string_view sql) : m_mode(mode), m_sql(sql), m_reuse(false)
    {
    }

    MysqlBinder(const MysqlBinder &other) = delete;

    MysqlBinder(MysqlBinder &&other) noexcept
        : m_mode(other.m_mode), m_sql(other.m_sql),
          m_params(std::move(m_params)), m_reuse(other.m_reuse)
    {
    }

    MysqlBinder &operator=(const MysqlBinder &other) = delete;

    MysqlBinder &reuse()
    {
        m_reuse = true;
        return *this;
    }

    template <class T>
    MysqlBinder &bindNumber(T *val)
        requires(std::is_arithmetic_v<T>)
    {
        if constexpr (refl::traits::is_signed_integral_v<T>)
        {
            if constexpr (sizeof(T) == 1)
            {
                m_params.emplace_back(MYSQL_BINDER_TYPE_INT8, 0, val);
            }
            else if constexpr (sizeof(T) == 2)
            {
                m_params.emplace_back(MYSQL_BINDER_TYPE_INT16, 0, val);
            }
            else if constexpr (sizeof(T) == 4)
            {
                m_params.emplace_back(MYSQL_BINDER_TYPE_INT32, 0, val);
            }
            else
            {
                m_params.emplace_back(MYSQL_BINDER_TYPE_INT64, 0, val);
            }
        }
        else if constexpr (refl::traits::is_unsigned_integral_v<T>)
        {
            if constexpr (sizeof(T) == 1)
            {
                m_params.emplace_back(MYSQL_BINDER_TYPE_UINT8, 0, val);
            }
            else if constexpr (sizeof(T) == 2)
            {
                m_params.emplace_back(MYSQL_BINDER_TYPE_UINT16, 0, val);
            }
            else if constexpr (sizeof(T) == 4)
            {
                m_params.emplace_back(MYSQL_BINDER_TYPE_UINT32, 0, val);
            }
            else
            {
                m_params.emplace_back(MYSQL_BINDER_TYPE_UINT64, 0, val);
            }
        }
        else if constexpr (std::is_floating_point_v<T>)
        {
            if constexpr (std::is_same_v<std::remove_cv_t<T>, float>)
            {
                m_params.emplace_back(MYSQL_BINDER_TYPE_FLOAT, 0, val);
            }
            else
            {
                m_params.emplace_back(MYSQL_BINDER_TYPE_DOUBLE, 0, val);
            }
        }
        else
        {
            m_params.emplace_back(MYSQL_BINDER_TYPE_BOOL, 0, val);
        }

        return *this;
    }

    MysqlBinder &bindString(const char *str)
    {
        m_params.emplace_back(MYSQL_BINDER_TYPE_TEXT, (uint32_t)(str == nullptr ? 0 : strlen(str)), str);
        return *this;
    }

    MysqlBinder &bindString(const std::string &str)
    {
        m_params.emplace_back(MYSQL_BINDER_TYPE_TEXT, (uint32_t)str.size(), str.c_str());
        return *this;
    }

    template <uint32_t N>
    MysqlBinder &bindString(char (&str)[N])
    {
        if (uint32_t len = (uint32_t)strlen(str); len > N)
        {
            m_params.emplace_back(MYSQL_BINDER_TYPE_TEXT, N, str);
        }
        else
        {
            m_params.emplace_back(MYSQL_BINDER_TYPE_TEXT, len, str);
        }

        return *this;
    }

    template <uint32_t N>
    MysqlBinder &bindString(char (*&str)[N])
    {
        if (uint32_t len = (uint32_t)strlen((const char *)str); len > N)
        {
            m_params.emplace_back(MYSQL_BINDER_TYPE_TEXT, N, str);
        }
        else
        {
            m_params.emplace_back(MYSQL_BINDER_TYPE_TEXT, len, str);
        }

        return *this;
    }

    MysqlBinder &bindBlob(const void *data, uint32_t len)
    {
        m_params.emplace_back(MYSQL_BINDER_TYPE_BLOB, len, data);
        return *this;
    }

    template <class T>
    MysqlBinder& bindBlob(std::vector<T>& vals)
    {
        if constexpr (std::is_same_v<std::remove_cvref_t<T>,std::string>)
        {
            uint32_t plen = 0;
            auto data = orm_val2blob(vals, &plen);
            m_params.emplace_back(MYSQL_BINDER_TYPE_BLOB, plen, data);
        }
        else
        {
            m_params.emplace_back(MYSQL_BINDER_TYPE_BLOB, (uint32_t)(vals.size() * sizeof(T)), vals.data());
        }

        return *this;
    }

    MysqlBinderMode mode() const
    {
        return m_mode;
    }

    std::string_view sql() const
    {
        return m_sql;
    }

    void setSql(std::string & sql)
    {
        m_sql = sql;
    }

private:
    // 用于解决 sql注入 问题
    MysqlBinderMode m_mode;
    std::string_view m_sql;  // 模板  select name, id, age from tab;
                             // select [] from []
   

    std::vector<MysqlBinderParam> m_params;  // name , id ,age ,tab
    bool m_reuse;
};

#endif // __MYSQL_BINDER_H__
