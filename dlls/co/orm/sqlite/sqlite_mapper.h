#ifndef __SQLITE_MAPPER_H__
#define __SQLITE_MAPPER_H__

#include "sqlite_binder.h"
#include "orm/orm_meta.h"
#include "orm/orm_result.h"

#include <array>

static inline constexpr auto sqliteStrLen(const char *str)
{
    size_t len = 0;

    while (str[len] != '\0')
    {
        len++;
    }

    return len;
}

static inline constexpr auto g_sqlitePrimaryKey = "PRIMARY KEY";
static inline constexpr auto g_sqlitePrimaryKeyLen = sqliteStrLen(g_sqlitePrimaryKey);
static inline constexpr auto g_sqliteUnique = "UNIQUE";
static inline constexpr auto g_sqliteUniqueLen = sqliteStrLen(g_sqliteUnique);
static inline constexpr auto g_sqliteNotNull = "NOT NULL";
static inline constexpr auto g_sqliteNotNullLen = sqliteStrLen(g_sqliteNotNull);
static inline constexpr auto g_sqliteAutoIncrement = "AUTOINCREMENT";
static inline constexpr auto g_sqliteAutoIncrementLen = sqliteStrLen(g_sqliteAutoIncrement);

static inline constexpr auto metaTypeMapName()
{
    std::array<const char *, 256> array{0};

    array[ORM_META_TYPE_BOOL] = "INTEGER";
    array[ORM_META_TYPE_CHAR] = "INTEGER";
    array[ORM_META_TYPE_S8] = "INTEGER";
    array[ORM_META_TYPE_U8] = "INTEGER";
    array[ORM_META_TYPE_S16] = "INTEGER";
    array[ORM_META_TYPE_U16] = "INTEGER";
    array[ORM_META_TYPE_S32] = "INTEGER";
    array[ORM_META_TYPE_U32] = "INTEGER";
    array[ORM_META_TYPE_S64] = "INTEGER";
    array[ORM_META_TYPE_U64] = "INTEGER";
    array[ORM_META_TYPE_FLOAT] = "REAL";
    array[ORM_META_TYPE_DOUBLE] = "REAL";

    array[ORM_META_TYPE_ARRAY_CHAR] = "TEXT";
    array[ORM_META_TYPE_ARRAY_S8] = "BLOB";
    array[ORM_META_TYPE_ARRAY_U8] = "BLOB";
    array[ORM_META_TYPE_ARRAY_S16] = "BLOB";
    array[ORM_META_TYPE_ARRAY_U16] = "BLOB";
    array[ORM_META_TYPE_ARRAY_S32] = "BLOB";
    array[ORM_META_TYPE_ARRAY_U32] = "BLOB";
    array[ORM_META_TYPE_ARRAY_S64] = "BLOB";
    array[ORM_META_TYPE_ARRAY_U64] = "BLOB";
    array[ORM_META_TYPE_ARRAY_FLOAT] = "BLOB";
    array[ORM_META_TYPE_ARRAY_DOUBLE] = "BLOB";

    array[ORM_META_TYPE_VECTOR_CHAR] = "BLOB";
    array[ORM_META_TYPE_VECTOR_S8] = "BLOB";
    array[ORM_META_TYPE_VECTOR_U8] = "BLOB";
    array[ORM_META_TYPE_VECTOR_S16] = "BLOB";
    array[ORM_META_TYPE_VECTOR_U16] = "BLOB";
    array[ORM_META_TYPE_VECTOR_S32] = "BLOB";
    array[ORM_META_TYPE_VECTOR_U32] = "BLOB";
    array[ORM_META_TYPE_VECTOR_S64] = "BLOB";
    array[ORM_META_TYPE_VECTOR_U64] = "BLOB";
    array[ORM_META_TYPE_VECTOR_FLOAT] = "BLOB";
    array[ORM_META_TYPE_VECTOR_DOUBLE] = "BLOB";

    array[ORM_META_TYPE_STRING] = "TEXT";
    array[ORM_META_TYPE_VECTOR_STRING] = "BLOB";

    array[ORM_META_TYPE_OBJ] = "BLOB";

    return array;
}

static inline constexpr auto g_metaType2Name = metaTypeMapName();

static inline constexpr auto metaTypeLen(OrmMetaType type)
{
    return sqliteStrLen(g_metaType2Name[type]);
}

class SqliteMapper
{
public:
    template <class T>
    static inline SqliteBinder createTable()
    {
        constexpr auto array = buildCreateTableSql<T>();

        return {SQLITE_BINDER_MODE_WRITE, array.data()};
    }

    template <class T>
    static inline SqliteBinder dropTable()
    {
        constexpr auto array = buildDropTableSql<T>();

        return {SQLITE_BINDER_MODE_WRITE, array.data()};
    }

    template <class T>
    static inline SqliteBinder insert()
    {
        constexpr auto array = buildInsertSql<T>();
        return {SQLITE_BINDER_MODE_WRITE, array.data()};
    }

    template <class T, class V>
    static inline SqliteBinder insert(const V &val)
    {
        constexpr auto array = buildInsertSql<T>();
        constexpr auto &metas = T::Meta::metas;
        constexpr auto size = metaSize<T>();

        SqliteBinder binder{SQLITE_BINDER_MODE_WRITE, array.data()};

        const char *pVal = (const char *)&val;

        for (int i = 0; i < size; i++)
        {
            auto &meta = metas[i];
            if (meta.isAutoIncrement)
            {
                binder << nullptr;
                continue;
            }

            switch (meta.type)
            {
            case ORM_META_TYPE_BOOL:
                binder << *(const bool *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_CHAR:
                binder << *(const char *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_S8:
                binder << *(const int8_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_S16:
                binder << *(const int16_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_S32:
                binder << *(const int32_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_S64:
                binder << *(const int64_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_U8:
                binder << *(const uint8_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_U16:
                binder << *(const uint16_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_U32:
                binder << *(const uint32_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_U64:
                binder << *(const uint64_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_FLOAT:
                binder << *(const float *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_DOUBLE:
                binder << *(const double *)(pVal + meta.offset);
                break;

            case ORM_META_TYPE_ARRAY_CHAR:
            {
                SqliteBinderParam param;
                param.type = SQLITE_BINDER_TYPE_TEXT;
                param.data = pVal + meta.offset;
                param.len = (uint32_t)meta.size;
                binder.bind(param);
            }
            break;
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
            {
                SqliteBinderParam param;
                param.type = SQLITE_BINDER_TYPE_BLOB;
                param.data = pVal + meta.offset;
                param.len = (uint32_t)meta.size;
                binder.bind(param);
            }
            break;

            case ORM_META_TYPE_VECTOR_CHAR:
                binder << *(const std::vector<char> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_S8:
                binder << *(const std::vector<int8_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_U8:
                binder << *(const std::vector<uint8_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_S16:
                binder << *(const std::vector<int16_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_U16:
                binder << *(const std::vector<uint16_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_S32:
                binder << *(const std::vector<int32_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_U32:
                binder << *(const std::vector<uint32_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_S64:
                binder << *(const std::vector<int64_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_U64:
                binder << *(const std::vector<uint64_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_FLOAT:
                binder << *(const std::vector<float> *)(pVal + meta.offset);
                break;

            case ORM_META_TYPE_STRING:
                binder << *(const std::string *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_STRING:
                binder << *(const std::vector<std::string> *)(pVal + meta.offset);
                break;

            case ORM_META_TYPE_OBJ:
            {
                SqliteBinderParam param;
                param.type = SQLITE_BINDER_TYPE_BLOB;
                param.data = pVal + meta.offset;
                param.len = (uint32_t)meta.size;
                binder.bind(param);
            }
            break;
            default:
                abort();
                break;
            }
        }

        return binder;
    }

    template <class T>
    static inline SqliteBinder insertOrReplace()
    {
        constexpr auto array = buildInsertOrReplaceSql<T>();
        return {SQLITE_BINDER_MODE_WRITE, array.data()};
    }

    template <class T, class V>
    static inline SqliteBinder insertOrReplace(const V &val)
    {
        constexpr auto array = buildInsertOrReplaceSql<T>();
        constexpr auto &metas = T::Meta::metas;
        constexpr auto size = metaSize<T>();

        SqliteBinder binder{SQLITE_BINDER_MODE_WRITE, array.data()};

        const char *pVal = (const char *)&val;

        for (int i = 0; i < size; i++)
        {
            auto &meta = metas[i];
            if (meta.isAutoIncrement)
            {
                binder << nullptr;
                continue;
            }

            switch (meta.type)
            {
            case ORM_META_TYPE_BOOL:
                binder << *(const bool *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_CHAR:
                binder << *(const char *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_S8:
                binder << *(const int8_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_S16:
                binder << *(const int16_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_S32:
                binder << *(const int32_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_S64:
                binder << *(const int64_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_U8:
                binder << *(const uint8_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_U16:
                binder << *(const uint16_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_U32:
                binder << *(const uint32_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_U64:
                binder << *(const uint64_t *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_FLOAT:
                binder << *(const float *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_DOUBLE:
                binder << *(const double *)(pVal + meta.offset);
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
            {
                SqliteBinderParam param;
                param.type = SQLITE_BINDER_TYPE_BLOB;
                param.data = pVal + meta.offset;
                param.len = (uint32_t)meta.size;
                binder.bind(param);
            }
            break;

            case ORM_META_TYPE_VECTOR_CHAR:
                binder << *(const std::vector<char> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_S8:
                binder << *(const std::vector<int8_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_U8:
                binder << *(const std::vector<uint8_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_S16:
                binder << *(const std::vector<int16_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_U16:
                binder << *(const std::vector<uint16_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_S32:
                binder << *(const std::vector<int32_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_U32:
                binder << *(const std::vector<uint32_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_S64:
                binder << *(const std::vector<int64_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_U64:
                binder << *(const std::vector<uint64_t> *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_FLOAT:
                binder << *(const std::vector<float> *)(pVal + meta.offset);
                break;

            case ORM_META_TYPE_STRING:
                binder << *(const std::string *)(pVal + meta.offset);
                break;
            case ORM_META_TYPE_VECTOR_STRING:
                binder << *(const std::vector<std::string> *)(pVal + meta.offset);
                break;

            case ORM_META_TYPE_OBJ:
            {
                SqliteBinderParam param;
                param.type = SQLITE_BINDER_TYPE_BLOB;
                param.data = pVal + meta.offset;
                param.len = (uint32_t)meta.size;
                binder.bind(param);
            }
            break;
            default:
                abort();
                break;
            }
        }

        return binder;
    }

    template <class T>
    static inline SqliteBinder select()
    {
        constexpr auto array = buildSelectSql<T>();
        return {SQLITE_BINDER_MODE_READ, array.data()};
    }

    template <class T>
    static inline SqliteBinder selectOderBy(std::string order)
    {
        constexpr auto array = buildSelectSql<T>();
        SqliteBinder binder(SQLITE_BINDER_MODE_READ, array.data());
        binder + " order by " + order;
      
        return binder;
    }

    template <class T>
    static inline SqliteBinder selectById(uint64_t id)
    {
        constexpr auto key = T::Meta::primaryKey();

        constexpr auto &metas = T::Meta::metas;
        static_assert(ormMetaJustOnePrimaryKey(metas) == 1, "must be just one primary key");

        constexpr auto array = buildSelectSql<T>();
        SqliteBinder binder(SQLITE_BINDER_MODE_READ, array.data());
        binder + " where " + key + "=?;";
        binder << id;
        return binder;
    }

    template <class T>
    static inline SqliteBinder remove()
    {
        constexpr auto array = buildDeleteSql<T>();
        return {SQLITE_BINDER_MODE_WRITE, array.data()};
    }

    template <class T>
    static inline SqliteBinder removeById(uint64_t id)
    {
        constexpr auto key = T::Meta::primaryKey();

        constexpr auto &metas = T::Meta::metas;
        static_assert(ormMetaJustOnePrimaryKey(metas) == 1, "must be just one primary key");

        SqliteBinder binder = remove<T>();
        binder + " where " + key + "=?;";
        binder << id;
        return binder;
    }

    template <class T>
    static inline SqliteBinder removeByIds(std::string ids)
    {
        constexpr auto key = T::Meta::primaryKey();

        constexpr auto& metas = T::Meta::metas;
        static_assert(ormMetaJustOnePrimaryKey(metas) == 1, "must be just one primary key");

        SqliteBinder binder = remove<T>();
        binder + " where " + key + " in (" + ids.c_str()  + ");";
        return binder;
    }

    template <class T>
    static inline SqliteBinder count()
    {
        constexpr auto array = buildCountSql<T>();
        return {SQLITE_BINDER_MODE_READ, array.data()};
    }

private:
    template <class T>
    static inline constexpr auto buildCreateTableSql()
    {
        constexpr auto head = "CREATE TABLE IF NOT EXISTS";
        constexpr auto headLen = sqliteStrLen(head);

        constexpr auto tableName = T::tableName();
        constexpr auto tableNameLen = sqliteStrLen(tableName);

        constexpr auto meta = colMetasJoin<T>();
        constexpr auto metaLen = colMetasLen<T>();

        constexpr auto len = headLen + 1 + tableNameLen + 1 + metaLen + 1 + 1;

        std::array<char, len + 1> array{};

        int offset = 0;
        for (int i = 0; i < headLen; i++)
        {
            array[offset++] = head[i];
        }

        array[offset++] = ' ';

        for (int i = 0; i < tableNameLen; i++)
        {
            array[offset++] = tableName[i];
        }

        array[offset++] = '(';

        for (int i = 0; i < metaLen; i++)
        {
            array[offset++] = meta[i];
        }

        array[offset++] = ')';
        array[offset++] = ';';

        return array;
    }

    template <class T>
    static inline constexpr auto buildDropTableSql()
    {
        constexpr auto head = "DROP TABLE IF EXISTS ";
        constexpr auto headLen = sqliteStrLen(head);

        constexpr auto tableName = T::tableName();
        constexpr auto tableNameLen = sqliteStrLen(tableName);

        constexpr auto len = headLen + tableNameLen + 1;

        std::array<char, len + 1> array{};

        int offset = 0;
        for (int i = 0; i < headLen; i++)
        {
            array[offset++] = head[i];
        }

        array[offset++] = ' ';

        for (int i = 0; i < tableNameLen; i++)
        {
            array[offset++] = tableName[i];
        }

        array[offset++] = ';';

        return array;
    }

    template <class T>
    static inline constexpr auto buildInsertSql()
    {
        constexpr auto head = "INSERT INTO";
        constexpr auto headLen = sqliteStrLen(head);

        constexpr auto tableName = T::tableName();
        constexpr auto tableNameLen = sqliteStrLen(tableName);

        constexpr auto value = "VALUES";
        constexpr auto valueLen = sqliteStrLen(value);

        constexpr auto size = metaSize<T>();
        constexpr auto placeholder = colPlaceholdersJoin<size>();
        constexpr auto placeholderLen = colPlaceholdersLen<size>();

        constexpr auto len = headLen + 1 + tableNameLen + 1 + valueLen + 1 + placeholderLen + 1 + 1;

        std::array<char, len + 1> array{};

        int offset = 0;
        for (int i = 0; i < headLen; i++)
        {
            array[offset++] = head[i];
        }

        array[offset++] = ' ';

        for (int i = 0; i < tableNameLen; i++)
        {
            array[offset++] = tableName[i];
        }

        array[offset++] = ' ';

        for (int i = 0; i < valueLen; i++)
        {
            array[offset++] = value[i];
        }

        array[offset++] = '(';

        for (int i = 0; i < placeholderLen; i++)
        {
            array[offset++] = placeholder[i];
        }

        array[offset++] = ')';
        array[offset++] = ';';

        return array;
    }

    template <class T>
    static inline constexpr auto buildInsertOrReplaceSql()
    {
        constexpr auto head = "INSERT OR REPLACE INTO";
        constexpr auto headLen = sqliteStrLen(head);

        constexpr auto tableName = T::tableName();
        constexpr auto tableNameLen = sqliteStrLen(tableName);

        constexpr auto value = "VALUES";
        constexpr auto valueLen = sqliteStrLen(value);

        constexpr auto size = metaSize<T>();
        constexpr auto placeholder = colPlaceholdersJoin<size>();
        constexpr auto placeholderLen = colPlaceholdersLen<size>();

        constexpr auto len = headLen + 1 + tableNameLen + 1 + valueLen + 1 + placeholderLen + 1 + 1;

        std::array<char, len + 1> array{};

        int offset = 0;
        for (int i = 0; i < headLen; i++)
        {
            array[offset++] = head[i];
        }

        array[offset++] = ' ';

        for (int i = 0; i < tableNameLen; i++)
        {
            array[offset++] = tableName[i];
        }

        array[offset++] = ' ';

        for (int i = 0; i < valueLen; i++)
        {
            array[offset++] = value[i];
        }

        array[offset++] = '(';

        for (int i = 0; i < placeholderLen; i++)
        {
            array[offset++] = placeholder[i];
        }

        array[offset++] = ')';
        array[offset++] = ';';

        return array;
    }

    template <class T>
    static inline constexpr auto buildSelectSql()
    {
        constexpr auto head = "SELECT";
        constexpr auto headLen = sqliteStrLen(head);

        constexpr auto cols = colNamesJoin<T>();
        constexpr auto colsLen = colNamesLen<T>();

        constexpr auto from = "FROM";
        constexpr auto fromLen = sqliteStrLen(from);

        constexpr auto tableName = T::tableName();
        constexpr auto tableNameLen = sqliteStrLen(tableName);

        constexpr auto len = headLen + 1 + colsLen + 1 + fromLen + 1 + tableNameLen;

        std::array<char, len + 1> array{};

        int offset = 0;
        for (int i = 0; i < headLen; i++)
        {
            array[offset++] = head[i];
        }

        array[offset++] = ' ';

        for (int i = 0; i < colsLen; i++)
        {
            array[offset++] = cols[i];
        }

        array[offset++] = ' ';

        for (int i = 0; i < fromLen; i++)
        {
            array[offset++] = from[i];
        }

        array[offset++] = ' ';

        for (int i = 0; i < tableNameLen; i++)
        {
            array[offset++] = tableName[i];
        }

        return array;
    }

    template <class T>
    static inline constexpr auto buildDeleteSql()
    {
        constexpr auto head = "DELETE FROM";
        constexpr auto headLen = sqliteStrLen(head);

        constexpr auto tableName = T::tableName();
        constexpr auto tableNameLen = sqliteStrLen(tableName);

        constexpr auto len = headLen + 1 + tableNameLen;

        std::array<char, len + 1> array{};

        int offset = 0;
        for (int i = 0; i < headLen; i++)
        {
            array[offset++] = head[i];
        }

        array[offset++] = ' ';

        for (int i = 0; i < tableNameLen; i++)
        {
            array[offset++] = tableName[i];
        }

        return array;
    }

    template <class T>
    static inline constexpr auto buildCountSql()
    {
        constexpr auto head = "SELECT";
        constexpr auto headLen = sqliteStrLen(head);

        constexpr auto count = "COUNT";
        constexpr auto countLen = sqliteStrLen(count);

        constexpr auto key = T::Meta::primaryKey();
        constexpr auto keyLen = sqliteStrLen(key);

        constexpr auto from = "FROM";
        constexpr auto fromLen = sqliteStrLen(from);

        constexpr auto tableName = T::tableName();
        constexpr auto tableNameLen = sqliteStrLen(tableName);

        constexpr auto len = headLen + 1 + countLen + 1 + keyLen + 1 + 1 + fromLen + 1 + tableNameLen;

        std::array<char, len + 1> array{};

        int offset = 0;
        for (int i = 0; i < headLen; i++)
        {
            array[offset++] = head[i];
        }

        array[offset++] = ' ';

        for (int i = 0; i < countLen; i++)
        {
            array[offset++] = count[i];
        }

        array[offset++] = '(';

        for (int i = 0; i < keyLen; i++)
        {
            array[offset++] = key[i];
        }

        array[offset++] = ')';

        array[offset++] = ' ';

        for (int i = 0; i < fromLen; i++)
        {
            array[offset++] = from[i];
        }

        array[offset++] = ' ';

        for (int i = 0; i < tableNameLen; i++)
        {
            array[offset++] = tableName[i];
        }

        return array;
    }

private:
    template <class T>
    static inline constexpr auto metaSize()
    {
        constexpr auto &metas = T::Meta::metas;
        return sizeof(metas) / sizeof(*metas);
    }

    template <class T>
    static inline constexpr auto colNames()
    {
        constexpr auto &metas = T::Meta::metas;
        constexpr auto size = sizeof(metas) / sizeof(*metas);

        std::array<const char *, size> ret{};

        for (int i = 0; i < size; i++)
        {
            ret[i] = metas[i].colName;
        }

        return ret;
    }

    template <class T>
    static inline constexpr auto colNamesLen()
    {
        constexpr auto &metas = T::Meta::metas;
        constexpr auto size = sizeof(metas) / sizeof(*metas);

        size_t acc = size - 1;
        for (size_t i = 0; i < size; i++)
        {
            auto &meta = metas[i];
            acc += sqliteStrLen(meta.colName);
        }

        return acc;
    }

    template <class T>
    static inline constexpr auto colNamesJoin()
    {
        constexpr auto names = colNames<T>();
        constexpr auto len = colNamesLen<T>() + 1;

        std::array<char, len> array{};
        int offset = 0;

        auto colLen = sqliteStrLen(names[0]);
        for (size_t j = 0; j < colLen; j++)
        {
            array[offset++] = names[0][j];
        }

        for (size_t i = 1; i < names.size(); i++)
        {
            array[offset++] = ',';

            colLen = sqliteStrLen(names[i]);
            for (size_t j = 0; j < colLen; j++)
            {
                array[offset++] = names[i][j];
            }
        }

        return array;
    }

    template <class T>
    static inline constexpr auto colMetasLen()
    {
        constexpr auto &metas = T::Meta::metas;
        constexpr auto size = sizeof(metas) / sizeof(*metas);

        size_t offset = 0;
        constexpr size_t primaryKeySize = ormMetaJustOnePrimaryKey(metas);
        if (primaryKeySize > 0)
        {
            offset += 2;
            offset += g_sqlitePrimaryKeyLen;
            offset += primaryKeySize;
        }

        size_t acc = offset + size - 1;
        for (size_t i = 0; i < size; i++)
        {
            auto &meta = metas[i];
            acc += sqliteStrLen(meta.colName);

            acc += 1 + metaTypeLen(meta.type);

            if (meta.isPrimaryKey)
            {
                acc += sqliteStrLen(meta.colName);

                if (meta.isAutoIncrement)
                {
                    acc += 1 + g_sqliteAutoIncrementLen;
                }
            }

            if (!meta.isNull)
            {
                acc += 1 + g_sqliteNotNullLen;
            }

            if (meta.isUnique)
            {
                acc += 1 + g_sqliteUniqueLen;
            }
        }

        return acc;
    }

    template <class T>
    static inline constexpr auto colMetasJoin()
    {
        constexpr auto &metas = T::Meta::metas;
        constexpr auto size = sizeof(metas) / sizeof(*metas);
        constexpr auto len = colMetasLen<T>() + 1;

        std::array<char, len> array{};
        int offset = 0;

        auto colLen = sqliteStrLen(metas[0].colName);
        for (size_t j = 0; j < colLen; j++)
        {
            array[offset++] = metas[0].colName[j];
        }

        array[offset++] = ' ';
        auto typeLen = metaTypeLen(metas[0].type);
        for (size_t j = 0; j < typeLen; j++)
        {
            array[offset++] = g_metaType2Name[metas[0].type][j];
        }

        if (!metas[0].isNull)
        {
            array[offset++] = ' ';
            for (int j = 0; j < g_sqliteNotNullLen; j++)
            {
                array[offset++] = g_sqliteNotNull[j];
            }
        }

        if (metas[0].isUnique)
        {
            array[offset++] = ' ';
            for (int j = 0; j < g_sqliteUniqueLen; j++)
            {
                array[offset++] = g_sqliteUnique[j];
            }
        }

        for (size_t i = 1; i < size; i++)
        {
            array[offset++] = ',';

            colLen = sqliteStrLen(metas[i].colName);
            for (size_t j = 0; j < colLen; j++)
            {
                array[offset++] = metas[i].colName[j];
            }

            array[offset++] = ' ';
            typeLen = metaTypeLen(metas[i].type);
            for (size_t j = 0; j < typeLen; j++)
            {
                array[offset++] = g_metaType2Name[metas[i].type][j];
            }

            if (!metas[i].isNull)
            {
                array[offset++] = ' ';
                for (size_t j = 0; j < g_sqliteNotNullLen; j++)
                {
                    array[offset++] = g_sqliteNotNull[j];
                }
            }

            if (metas[i].isUnique)
            {
                array[offset++] = ' ';
                for (size_t j = 0; j < g_sqliteUniqueLen; j++)
                {
                    array[offset++] = g_sqliteUnique[j];
                }
            }
        }

        constexpr auto primaryKeySize = ormMetaJustOnePrimaryKey(metas);
        if (primaryKeySize > 0)
        {
            array[offset++] = ',';
            for (size_t j = 0; j < g_sqlitePrimaryKeyLen; j++)
            {
                array[offset++] = g_sqlitePrimaryKey[j];
            }
            array[offset++] = '(';

            for (size_t i = 0; i < size; i++)
            {
                if (metas[i].isPrimaryKey)
                {
                    colLen = sqliteStrLen(metas[i].colName);
                    for (size_t j = 0; j < colLen; j++)
                    {
                        array[offset++] = metas[i].colName[j];
                    }

                    if (metas[i].isAutoIncrement)
                    {
                        array[offset++] = ' ';
                        for (size_t j = 0; j < g_sqliteAutoIncrementLen; j++)
                        {
                            array[offset++] = g_sqliteAutoIncrement[j];
                        }
                    }

                    array[offset++] = ',';
                }
            }

            array[offset - 1] = ')';
        }

        return array;
    }

    template <size_t N>
    static inline constexpr auto colPlaceholdersLen()
    {
        static_assert(N > 0, "N must > 0");
        return N * 2 - 1;
    }

    template <size_t N>
    static inline constexpr auto colPlaceholdersJoin()
    {
        constexpr auto len = colPlaceholdersLen<N>();

        std::array<char, len + 1> array{};
        size_t offset = 0;
        array[offset++] = '?';

        for (size_t i = 1; i < N; i++)
        {
            array[offset++] = ',';
            array[offset++] = '?';
        }

        return array;
    }
};

#endif // __SQLITE_MAPPER_H__
