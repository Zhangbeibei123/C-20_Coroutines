#ifndef __ORM_RESULT_H__
#define __ORM_RESULT_H__

#include "orm_meta.h"
#include "orm_traits.h"
#include "orm_transform.h"

#include <stdint.h>

#include <string>
#include <vector>
#include <memory>
#include "assert.h"

enum OrmResultType : uint8_t
{
    ORM_RESULT_TYPE_UNKNOWN,
    ORM_RESULT_TYPE_NULL,
    ORM_RESULT_TYPE_INTEGER,
    ORM_RESULT_TYPE_DOUBLE,
    ORM_RESULT_TYPE_TEXT,
    ORM_RESULT_TYPE_RAW,
    ORM_RESULT_TYPE_BLOB,
};

struct OrmResultCol
{
    OrmResultType type;

    union
    {
        int64_t s64;
        uint64_t u64;
        double d;
        char* data;
    };

    uint32_t len;

    OrmResultCol() : type(ORM_RESULT_TYPE_UNKNOWN), data(nullptr), len(0)
    {
    }

    ~OrmResultCol()
    {
        switch (type)
        {
        case ORM_RESULT_TYPE_TEXT:
        case ORM_RESULT_TYPE_RAW:
        case ORM_RESULT_TYPE_BLOB:
            if (data != nullptr)
            {
                delete[] data;
            }
            break;
        default:
            break;
        }
    }

    OrmResultCol(const OrmResultCol& other) = delete;

    OrmResultCol& operator=(const OrmResultCol& other) = delete;
};

struct OrmResultRow
{
    uint32_t size;
    OrmResultCol* cols;

    OrmResultRow() : cols(nullptr), size(0)
    {
    }

    ~OrmResultRow()
    {
        if (cols != nullptr)
        {
            delete[] cols;
        }
    }

    OrmResultRow(const OrmResultRow& other) = delete;

    OrmResultRow& operator=(const OrmResultRow& other) = delete;

    template <class T, class V>
    V toValue()
    {
        static constexpr auto &metas = T::Meta::metas;
        static constexpr auto metaSize = sizeof(metas) / sizeof(*metas);
        assert(metaSize == size);

        V val;
        char* pVal = (char*)&val;
        for (uint32_t i = 0; i < metaSize; i++)
        {
            switch (metas[i].type)
            {
            case ORM_META_TYPE_BOOL:
                *(bool*)(pVal + metas[i].offset) = (bool)cols[i].s64;
                break;
            case ORM_META_TYPE_CHAR:
                *(char*)(pVal + metas[i].offset) = (char)cols[i].s64;
                break;
            case ORM_META_TYPE_S8:
                *(int8_t*)(pVal + metas[i].offset) = (int8_t)cols[i].s64;
                break;
            case ORM_META_TYPE_S16:
                *(int16_t*)(pVal + metas[i].offset) = (int16_t)cols[i].s64;
                break;
            case ORM_META_TYPE_S32:
                *(int32_t*)(pVal + metas[i].offset) = (int32_t)cols[i].s64;
                break;
            case ORM_META_TYPE_S64:
                *(int64_t*)(pVal + metas[i].offset) = (int64_t)cols[i].s64;
                break;
            case ORM_META_TYPE_U8:
                *(uint8_t*)(pVal + metas[i].offset) = (uint8_t)cols[i].u64;
                break;
            case ORM_META_TYPE_U16:
                *(uint16_t*)(pVal + metas[i].offset) = (uint16_t)cols[i].u64;
                break;
            case ORM_META_TYPE_U32:
                *(uint32_t*)(pVal + metas[i].offset) = (uint32_t)cols[i].u64;
                break;
            case ORM_META_TYPE_U64:
                *(uint64_t*)(pVal + metas[i].offset) = (uint64_t)cols[i].u64;
                break;
            case ORM_META_TYPE_FLOAT:
                *(float*)(pVal + metas[i].offset) = (float)cols[i].d;
                break;
            case ORM_META_TYPE_DOUBLE:
                *(double*)(pVal + metas[i].offset) = cols[i].d;
                break;
            case ORM_META_TYPE_ARRAY_CHAR:
            case ORM_META_TYPE_ARRAY_S8:
            case ORM_META_TYPE_ARRAY_U8:
            case ORM_META_TYPE_ARRAY_S16:
            case ORM_META_TYPE_ARRAY_U16:
            case ORM_META_TYPE_ARRAY_S32:
            case ORM_META_TYPE_ARRAY_U32:
            case ORM_META_TYPE_ARRAY_S64:
            case ORM_META_TYPE_ARRAY_U64:
            case ORM_META_TYPE_ARRAY_FLOAT:
            case ORM_META_TYPE_ARRAY_DOUBLE:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
					memset(pVal + metas[i].offset, 0, metas[i].size);
                    memcpy_s(pVal + metas[i].offset, cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_CHAR:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<char> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len);
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_S8:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<int8_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len);
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_U8:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<uint8_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len);
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_S16:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<int16_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(int16_t));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_U16:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<uint16_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(uint16_t));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_S32:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<int32_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(int32_t));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_U32:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<uint32_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(uint32_t));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_S64:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<int64_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(int64_t));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_U64:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<uint64_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(uint64_t));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_FLOAT:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<float> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(float));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_DOUBLE:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<double> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(double));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;

            case ORM_META_TYPE_STRING:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    *(std::string*)(pVal + metas[i].offset) = std::string(cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_STRING:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<std::string> *)(pVal + metas[i].offset);
                    orm_blob2val(cols[i].data, cols[i].len, vec);
                }
                break;
            case ORM_META_TYPE_OBJ:
                if (cols[i].data != nullptr && cols[i].len == (uint32_t)metas[i].size)
                {
                    memmove_s(pVal + metas[i].offset, cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            default:
                abort();
                break;
            }
        }
        return val;
    }

    template <class T, class V>
    std::shared_ptr<V> toSharedValue()
    {
        static constexpr auto& metas = T::Meta::metas;
        static constexpr auto metaSize = sizeof(metas) / sizeof(*metas);
        assert(metaSize == size);

        auto val = std::make_shared<V>();
        char* pVal = (char*)val.get();
        for (uint32_t i = 0; i < metaSize; i++)
        {
            switch (metas[i].type)
            {
            case ORM_META_TYPE_BOOL:
                *(bool*)(pVal + metas[i].offset) = (bool)cols[i].s64;
                break;
            case ORM_META_TYPE_CHAR:
                *(char*)(pVal + metas[i].offset) = (char)cols[i].s64;
                break;
            case ORM_META_TYPE_S8:
                *(int8_t*)(pVal + metas[i].offset) = (int8_t)cols[i].s64;
                break;
            case ORM_META_TYPE_S16:
                *(int16_t*)(pVal + metas[i].offset) = (int16_t)cols[i].s64;
                break;
            case ORM_META_TYPE_S32:
                *(int32_t*)(pVal + metas[i].offset) = (int32_t)cols[i].s64;
                break;
            case ORM_META_TYPE_S64:
                *(int64_t*)(pVal + metas[i].offset) = (int64_t)cols[i].s64;
                break;
            case ORM_META_TYPE_U8:
                *(uint8_t*)(pVal + metas[i].offset) = (uint8_t)cols[i].u64;
                break;
            case ORM_META_TYPE_U16:
                *(uint16_t*)(pVal + metas[i].offset) = (uint16_t)cols[i].u64;
                break;
            case ORM_META_TYPE_U32:
                *(uint32_t*)(pVal + metas[i].offset) = (uint32_t)cols[i].u64;
                break;
            case ORM_META_TYPE_U64:
                *(uint64_t*)(pVal + metas[i].offset) = (uint64_t)cols[i].u64;
                break;
            case ORM_META_TYPE_FLOAT:
                *(float*)(pVal + metas[i].offset) = (float)cols[i].d;
                break;
            case ORM_META_TYPE_DOUBLE:
                *(double*)(pVal + metas[i].offset) = cols[i].d;
                break;
            case ORM_META_TYPE_ARRAY_CHAR:
            case ORM_META_TYPE_ARRAY_S8:
            case ORM_META_TYPE_ARRAY_U8:
            case ORM_META_TYPE_ARRAY_S16:
            case ORM_META_TYPE_ARRAY_U16:
            case ORM_META_TYPE_ARRAY_S32:
            case ORM_META_TYPE_ARRAY_U32:
            case ORM_META_TYPE_ARRAY_S64:
            case ORM_META_TYPE_ARRAY_U64:
            case ORM_META_TYPE_ARRAY_FLOAT:
            case ORM_META_TYPE_ARRAY_DOUBLE:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
					memset(pVal + metas[i].offset, 0, metas[i].size);
                    memcpy_s(pVal + metas[i].offset, cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_CHAR:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<char> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len);
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_S8:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<int8_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len);
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_U8:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<uint8_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len);
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_S16:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<int16_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(int16_t));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_U16:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<uint16_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(uint16_t));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_S32:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<int32_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(int32_t));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_U32:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<uint32_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(uint32_t));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_S64:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<int64_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(int64_t));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_U64:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<uint64_t> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(uint64_t));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_FLOAT:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<float> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(float));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_DOUBLE:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<double> *)(pVal + metas[i].offset);
                    vec.resize(cols[i].len / sizeof(double));
                    memcpy_s(&vec[0], cols[i].len, cols[i].data, cols[i].len);
                }
                break;

            case ORM_META_TYPE_STRING:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    *(std::string*)(pVal + metas[i].offset) = std::string(cols[i].data, cols[i].len);
                }
                break;
            case ORM_META_TYPE_VECTOR_STRING:
                if (cols[i].data != nullptr && cols[i].len > 0)
                {
                    auto& vec = *(std::vector<std::string> *)(pVal + metas[i].offset);
                    orm_blob2val(cols[i].data, cols[i].len, vec);
                }
                break;
            case ORM_META_TYPE_OBJ:
                if (cols[i].data != nullptr && cols[i].len == (uint32_t)metas[i].size)
                {
                    memmove_s(pVal + metas[i].offset, cols[i].len, cols[i].data, cols[i].len);
                }
                break;
            default:
                abort();
                break;
            }
        }
        return val;
    }
};

struct OrmResult
{
    bool success;
    int errCode;
    std::string errMsg;

    std::vector<OrmResultRow*> rows;

    uint64_t lastInsertId;
    uint64_t affectedRows;

    OrmResult() : success(false), errCode(0), lastInsertId(0), affectedRows(0)
    {
    }

    ~OrmResult()
    {
        for (auto& row : rows)
        {
            delete row;
        }
    }

    OrmResult(const OrmResult& other) = delete;

    OrmResult& operator=(const OrmResult& other) = delete;

    OrmResult(OrmResult&& other) noexcept
        : success(other.success), errCode(other.errCode), errMsg(std::move(other.errMsg)),
        rows(std::move(other.rows)), lastInsertId(other.lastInsertId), affectedRows(other.affectedRows)
    {
    }

    OrmResult& operator=(OrmResult&& other) noexcept
    {
        if (this == &other)
        {
            return *this;
        }

        success = other.success;
        errCode = other.errCode;
        errMsg = std::move(other.errMsg);

        rows.swap(other.rows);

        return *this;
    }

    template <class T, class V, class C = std::vector<V>>
    C toValues()
    {
        if (rows.empty())
        {
            return {};
        }

        C values;
        if constexpr (refl::traits::is_vector_v<C>)
        {
            values.reserve(rows.size());
        }

        for (uint32_t i = 0; i < rows.size(); i++)
        {
            values.emplace_back(rows[i]->toValue<T, V>());
        }

        return values;
    }

    template <class T, class V, class C = std::vector<std::shared_ptr<V>>>
    C toSharedValues()
    {
        if (rows.empty())
        {
            return {};
        }

        C values;
        if constexpr (refl::traits::is_vector_v<C>)
        {
            values.reserve(rows.size());
        }

        for (size_t i = 0; i < rows.size(); i++)
        {
            values.emplace_back(rows[i]->toSharedValue<T, V>());
        }

        return values;
    }
};

#endif // __ORM_RESULT_H__
