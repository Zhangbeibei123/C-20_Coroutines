#ifndef __ORM_META_H__
#define __ORM_META_H__

#include "orm_traits.h"

#include "dllist.h"

#include <vector>
#include <stddef.h>
#include <string>
#include <string_view>
#include <array>
#include <algorithm>
#include <numeric>

enum OrmMetaType
{
    ORM_META_TYPE_UNKNOWN,
    ORM_META_TYPE_BOOL,
    ORM_META_TYPE_CHAR,
    ORM_META_TYPE_S8,
    ORM_META_TYPE_U8,
    ORM_META_TYPE_S16,
    ORM_META_TYPE_U16,
    ORM_META_TYPE_S32,
    ORM_META_TYPE_U32,
    ORM_META_TYPE_S64,
    ORM_META_TYPE_U64,
    ORM_META_TYPE_FLOAT,
    ORM_META_TYPE_DOUBLE,
    ORM_META_TYPE_ARRAY_CHAR,
    ORM_META_TYPE_ARRAY_S8,
    ORM_META_TYPE_ARRAY_U8,
    ORM_META_TYPE_ARRAY_S16,
    ORM_META_TYPE_ARRAY_U16,
    ORM_META_TYPE_ARRAY_S32,
    ORM_META_TYPE_ARRAY_U32,
    ORM_META_TYPE_ARRAY_S64,
    ORM_META_TYPE_ARRAY_U64,
    ORM_META_TYPE_ARRAY_FLOAT,
    ORM_META_TYPE_ARRAY_DOUBLE,
    ORM_META_TYPE_VECTOR_CHAR,
    ORM_META_TYPE_VECTOR_S8,
    ORM_META_TYPE_VECTOR_U8,
    ORM_META_TYPE_VECTOR_S16,
    ORM_META_TYPE_VECTOR_U16,
    ORM_META_TYPE_VECTOR_S32,
    ORM_META_TYPE_VECTOR_U32,
    ORM_META_TYPE_VECTOR_S64,
    ORM_META_TYPE_VECTOR_U64,
    ORM_META_TYPE_VECTOR_FLOAT,
    ORM_META_TYPE_VECTOR_DOUBLE,

    ORM_META_TYPE_STRING,
    ORM_META_TYPE_VECTOR_STRING,

    ORM_META_TYPE_OBJ,
};

struct OrmMeta
{
    OrmMetaType type;

    const char *colName;

    const size_t offset;
    const size_t size;

    const bool isPrimaryKey;
    const bool isAutoIncrement;
    const bool isNull;
    const bool isUnique;
};

template <class T>
static inline constexpr auto ormMetaType()
{
    constexpr OrmMetaType type = std::is_same_v<T, bool>       ? ORM_META_TYPE_BOOL
                                 : std::is_same_v<T, char>     ? ORM_META_TYPE_CHAR
                                 : std::is_same_v<T, int8_t>   ? ORM_META_TYPE_S8
                                 : std::is_same_v<T, uint8_t>  ? ORM_META_TYPE_U8
                                 : std::is_same_v<T, int16_t>  ? ORM_META_TYPE_S16
                                 : std::is_same_v<T, uint16_t> ? ORM_META_TYPE_U16
                                 : std::is_same_v<T, int32_t>  ? ORM_META_TYPE_S32
                                 : std::is_same_v<T, uint32_t> ? ORM_META_TYPE_U32
                                 : std::is_same_v<T, int64_t>  ? ORM_META_TYPE_S64
                                 : std::is_same_v<T, uint64_t> ? ORM_META_TYPE_U64
                                 : std::is_same_v<T, float>    ? ORM_META_TYPE_FLOAT
                                 : std::is_same_v<T, double>   ? ORM_META_TYPE_DOUBLE

                                 : std::is_bounded_array_v<T> && std::is_same_v<std::remove_extent_t<T>, char>     ? ORM_META_TYPE_ARRAY_CHAR
                                 : std::is_bounded_array_v<T> && std::is_same_v<std::remove_extent_t<T>, int8_t>   ? ORM_META_TYPE_ARRAY_S8
                                 : std::is_bounded_array_v<T> && std::is_same_v<std::remove_extent_t<T>, uint8_t>  ? ORM_META_TYPE_ARRAY_U8
                                 : std::is_bounded_array_v<T> && std::is_same_v<std::remove_extent_t<T>, int16_t>  ? ORM_META_TYPE_ARRAY_S16
                                 : std::is_bounded_array_v<T> && std::is_same_v<std::remove_extent_t<T>, uint16_t> ? ORM_META_TYPE_ARRAY_U16
                                 : std::is_bounded_array_v<T> && std::is_same_v<std::remove_extent_t<T>, int32_t>  ? ORM_META_TYPE_ARRAY_S32
                                 : std::is_bounded_array_v<T> && std::is_same_v<std::remove_extent_t<T>, uint32_t> ? ORM_META_TYPE_ARRAY_U32
                                 : std::is_bounded_array_v<T> && std::is_same_v<std::remove_extent_t<T>, int64_t>  ? ORM_META_TYPE_ARRAY_S64
                                 : std::is_bounded_array_v<T> && std::is_same_v<std::remove_extent_t<T>, uint64_t> ? ORM_META_TYPE_ARRAY_U64
                                 : std::is_bounded_array_v<T> && std::is_same_v<std::remove_extent_t<T>, float>    ? ORM_META_TYPE_ARRAY_FLOAT
                                 : std::is_bounded_array_v<T> && std::is_same_v<std::remove_extent_t<T>, double>   ? ORM_META_TYPE_ARRAY_DOUBLE

                                 : std::is_same_v<T, std::vector<char>>     ? ORM_META_TYPE_VECTOR_CHAR
                                 : std::is_same_v<T, std::vector<int8_t>>   ? ORM_META_TYPE_VECTOR_S8
                                 : std::is_same_v<T, std::vector<uint8_t>>  ? ORM_META_TYPE_VECTOR_U8
                                 : std::is_same_v<T, std::vector<int16_t>>  ? ORM_META_TYPE_VECTOR_S16
                                 : std::is_same_v<T, std::vector<uint16_t>> ? ORM_META_TYPE_VECTOR_U16
                                 : std::is_same_v<T, std::vector<int32_t>>  ? ORM_META_TYPE_VECTOR_S32
                                 : std::is_same_v<T, std::vector<uint32_t>> ? ORM_META_TYPE_VECTOR_U32
                                 : std::is_same_v<T, std::vector<int64_t>>  ? ORM_META_TYPE_VECTOR_S64
                                 : std::is_same_v<T, std::vector<uint64_t>> ? ORM_META_TYPE_VECTOR_U64
                                 : std::is_same_v<T, std::vector<float>>    ? ORM_META_TYPE_VECTOR_FLOAT
                                 : std::is_same_v<T, std::vector<double>>   ? ORM_META_TYPE_VECTOR_DOUBLE

                                 : std::is_same_v<T, std::string>              ? ORM_META_TYPE_STRING
                                 : std::is_same_v<T, std::vector<std::string>> ? ORM_META_TYPE_VECTOR_STRING

                                 : refl::traits::is_trivially_class_v<T> ? ORM_META_TYPE_OBJ
                                                                         : ORM_META_TYPE_UNKNOWN;

    static_assert(type != ORM_META_TYPE_UNKNOWN, "not support data type!");

    return type;
}

template <size_t N>
static inline constexpr auto ormMetaPrimaryKey(const OrmMeta (&array)[N])
{
    for (int i = 0; i < N; i++)
    {
        if (array[i].isPrimaryKey)
        {
            return array[i].colName;
        }
    }

    return (const char *)nullptr;
}

template <size_t N>
static inline constexpr auto ormMetaHasDuplicates(const OrmMeta (&array)[N])
{
    for (size_t i = 1; i < N; i++)
    {
        for (size_t j = 0; j < i; j++)
        {
            if (array[i].colName == array[j].colName)
            {
                return true;
            }
        }
    }

    return false;
}

template <size_t N>
static inline constexpr auto ormMetaJustOnePrimaryKey(const OrmMeta (&array)[N])
{
    uint32_t count = 0;
    for (size_t i = 0; i < N; i++)
    {
        if (array[i].isPrimaryKey)
        {
            count++;
        }
    }

    return count;
}

static inline constexpr auto ormNameIsKeyword(const char *str)
{
    constexpr const char *keywords[] = {"group", "delete", "unique", "primary", "not", "null", "autoincrement"};
    for (auto keyword : keywords)
    {
        if (keyword == str)
        {
            return true;
        }
    }

    return false;
}

#define ORM_NAME(name)

#define ORM_FIELD(name, isKey, isAuto, isNull, isUnique)                                           \
    {                                                                                              \
        ormMetaType<decltype(type::name)>(),                                                       \
            ormNameIsKeyword(#name) ? "_" #name : #name, offsetof(type, name), sizeof(type::name), \
            isKey, isAuto, isNull, isUnique                                                        \
    }

#define ORM_FIELD_PRIMARY_KEY(name) ORM_FIELD(name, true, false, false, false)

#define ORM_FIELD_PRIMARY_KEY_AUTO(name) ORM_FIELD(name, true, true, false, false)

#define ORM_FIELD_NULL(name) ORM_FIELD(name, false, false, true, false)

#define ORM_FIELD_NOT_NULL(name) ORM_FIELD(name, false, false, false, false)

#define ORM_FIELD_UNIQUE(name) ORM_FIELD(name, false, false, false, true)

#define ORM_FIELD_SUB(name, subName, isKey, isAuto, isNull, isUnique)                                                    \
    {                                                                                                                    \
        ormMetaType<decltype(decltype(name)::subName)>(),                                                                \
            #name## #subName, offsetof(type, name) + offsetof(decltype(name), subName), sizeof(decltype(name)::subName), \
            isKey, isAuto, isNull, isUnique                                                                              \
    }

#define ORM_FIELD_SUB_PRIMARY_KEY(name, subName) ORM_FIELD_SUB(name, subName, true, false, false, false)

#define ORM_FIELD_SUB_PRIMARY_KEY_AUTO(name, subName) ORM_FIELD_SUB(name, subName, true, true, false, false)

#define ORM_FIELD_SUB_NULL(name, subName) ORM_FIELD_SUB(name, subName, false, false, true, false)

#define ORM_FIELD_SUB_NOT_NULL(name, subName) ORM_FIELD_SUB(name, subName, false, false, false, false)

#define ORM_FIELD_SUB_UNIQUE(name, subName) ORM_FIELD_SUB(name, subName, false, false, false, true)

#define ORM_TABLE_NAME(Name)                     \
    struct Name                                  \
    {                                            \
        struct Meta;                             \
                                                 \
        static inline constexpr auto tableName() \
        {                                        \
            return #Name;                        \
        }                                        \
    }

#define ORM_TABLE_FIELDS(Type, Name, ...)                                 \
    struct Type::Name::Meta                                               \
    {                                                                     \
        using type = typename Type;                                       \
                                                                          \
        static inline constexpr OrmMeta metas[] = {__VA_ARGS__};          \
                                                                          \
        static inline constexpr auto primaryKey()                         \
        {                                                                 \
            return ormMetaPrimaryKey(metas);                              \
        }                                                                 \
                                                                          \
        static_assert(!ormMetaHasDuplicates(metas), "repeat col names!"); \
    }

template <class T, class V>
static inline std::string ormValue2JsonString(V &val)
{
    constexpr auto &metas = T::Meta::metas;
    constexpr auto metaSize = sizeof(metas) / sizeof(*metas);

    std::string ret;
    char *pVal = (char *)&val;
    for (uint32_t i = 0; i < metaSize; i++)
    {
        ret += metas[i].colName;
        ret += " : ";
        switch (metas[i].type)
        {
        case ORM_META_TYPE_BOOL:
            ret += std::to_string(*(bool *)(pVal + metas[i].offset));
            break;
        case ORM_META_TYPE_CHAR:
            ret += std::to_string(*(char *)(pVal + metas[i].offset));
            break;
        case ORM_META_TYPE_S8:
            ret += std::to_string(*(int8_t *)(pVal + metas[i].offset));
            break;
        case ORM_META_TYPE_S16:
            ret += std::to_string(*(int16_t *)(pVal + metas[i].offset));
            break;
        case ORM_META_TYPE_S32:
            ret += std::to_string(*(int32_t *)(pVal + metas[i].offset));
            break;
        case ORM_META_TYPE_S64:
            ret += std::to_string(*(int64_t *)(pVal + metas[i].offset));
            break;
        case ORM_META_TYPE_U8:
            ret += std::to_string(*(uint8_t *)(pVal + metas[i].offset));
            break;
        case ORM_META_TYPE_U16:
            ret += std::to_string(*(uint16_t *)(pVal + metas[i].offset));
            break;
        case ORM_META_TYPE_U32:
            ret += std::to_string(*(uint32_t *)(pVal + metas[i].offset));
            break;
        case ORM_META_TYPE_U64:
            ret += std::to_string(*(uint64_t *)(pVal + metas[i].offset));
            break;
        case ORM_META_TYPE_FLOAT:
            ret += std::to_string(*(float *)(pVal + metas[i].offset));
            break;
        case ORM_META_TYPE_DOUBLE:
            ret += std::to_string(*(double *)(pVal + metas[i].offset));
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
            ret += "[]";
            break;
        case ORM_META_TYPE_VECTOR_CHAR:
        {
            auto &vec = *(std::vector<char> *)(pVal + metas[i].offset);
            ret += "[";
            for (auto &val : vec)
            {
                ret += std::to_string(val);
                ret += " ";
            }
            ret += "]";
        }
        break;
        case ORM_META_TYPE_VECTOR_S8:
        {
            auto &vec = *(std::vector<int8_t> *)(pVal + metas[i].offset);
            ret += "[";
            for (auto &val : vec)
            {
                ret += std::to_string(val);
                ret += " ";
            }
            ret += "]";
        }
        break;
        case ORM_META_TYPE_VECTOR_U8:
        {
            auto &vec = *(std::vector<uint8_t> *)(pVal + metas[i].offset);
            ret += "[";
            for (auto &val : vec)
            {
                ret += std::to_string(val);
                ret += " ";
            }
            ret += "]";
        }
        break;
        case ORM_META_TYPE_VECTOR_S16:
        {
            auto &vec = *(std::vector<int16_t> *)(pVal + metas[i].offset);
            ret += "[";
            for (auto &val : vec)
            {
                ret += std::to_string(val);
                ret += " ";
            }
            ret += "]";
        }
        break;
        case ORM_META_TYPE_VECTOR_U16:
        {
            auto &vec = *(std::vector<uint16_t> *)(pVal + metas[i].offset);
            ret += "[";
            for (auto &val : vec)
            {
                ret += std::to_string(val);
                ret += " ";
            }
            ret += "]";
        }
        break;
        case ORM_META_TYPE_VECTOR_S32:
        {
            auto &vec = *(std::vector<int32_t> *)(pVal + metas[i].offset);
            ret += "[";
            for (auto &val : vec)
            {
                ret += std::to_string(val);
                ret += " ";
            }
            ret += "]";
        }
        break;
        case ORM_META_TYPE_VECTOR_U32:
        {
            auto &vec = *(std::vector<uint32_t> *)(pVal + metas[i].offset);
            ret += "[";
            for (auto &val : vec)
            {
                ret += std::to_string(val);
                ret += " ";
            }
            ret += "]";
        }
        break;
        case ORM_META_TYPE_VECTOR_S64:
        {
            auto &vec = *(std::vector<int64_t> *)(pVal + metas[i].offset);
            ret += "[";
            for (auto &val : vec)
            {
                ret += std::to_string(val);
                ret += " ";
            }
            ret += "]";
        }
        break;
        case ORM_META_TYPE_VECTOR_U64:
        {
            auto &vec = *(std::vector<uint64_t> *)(pVal + metas[i].offset);
            ret += "[";
            for (auto &val : vec)
            {
                ret += std::to_string(val);
                ret += " ";
            }
            ret += "]";
        }
        break;
        case ORM_META_TYPE_VECTOR_FLOAT:
        {
            auto &vec = *(std::vector<float> *)(pVal + metas[i].offset);
            ret += "[";
            for (auto &val : vec)
            {
                ret += std::to_string(val);
                ret += " ";
            }
            ret += "]";
        }
        break;
        case ORM_META_TYPE_VECTOR_DOUBLE:
        {
            auto &vec = *(std::vector<double> *)(pVal + metas[i].offset);
            ret += "[";
            for (auto &val : vec)
            {
                ret += std::to_string(val);
                ret += " ";
            }
            ret += "]";
        }
        break;

        case ORM_META_TYPE_STRING:
            ret += *(std::string *)(pVal + metas[i].offset);
            break;
        case ORM_META_TYPE_VECTOR_STRING:
        {
            auto &vec = *(std::vector<std::string> *)(pVal + metas[i].offset);
            ret += "[";
            for (auto &val : vec)
            {
                ret += val;
                ret += " ";
            }
            ret += "]";
        }
        break;
        case ORM_META_TYPE_OBJ:
            ret += "{}";
            break;
        default:
            abort();
            break;
        }

        ret += ",";
    }

    return ret;
}

#endif // __ORM_META_H__
