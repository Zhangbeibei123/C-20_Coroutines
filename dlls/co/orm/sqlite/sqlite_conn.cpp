#include "sqlite_conn.h"

#include "sqlite3.h"

#include "orm/orm_transform.h"

#include "dllist.h"
#include "heap.h"

#include <Windows.h>

#include <string>
#include <vector>

#include <mutex>
#include <map>

static std::once_flag g_sqliteOnceInit;

constexpr auto QUERY_CLEAR_TIME_OUT = 2 * 60;

static void sqliteOnceInit()
{
    auto ret = sqlite3_config(SQLITE_CONFIG_MULTITHREAD);
    if (ret != SQLITE_OK)
    {
        abort();
    }
}

static char *utf8ToGb2312(const char *data, uint32_t size, uint32_t *pLen)
{
    int wLen = MultiByteToWideChar(CP_UTF8, 0, data, -1, nullptr, 0);
    wchar_t *wBuf = new wchar_t[wLen + 1];
    memset(wBuf, 0, sizeof(wchar_t) * wLen);
    MultiByteToWideChar(CP_UTF8, 0, data, size, wBuf, wLen);

    int len = WideCharToMultiByte(CP_ACP, 0, wBuf, -1, nullptr, 0, nullptr, nullptr);
    char *buf = new char[len + 1];
    memset(buf, 0, sizeof(char) * len);
    WideCharToMultiByte(CP_ACP, 0, wBuf, wLen, buf, len, nullptr, nullptr);

    delete[] wBuf;

    if (pLen != nullptr)
    {
        *pLen = len - 1;
    }

    return buf;
}

static char *gb2312ToUtf8(const char *data, uint32_t size, uint32_t *pLen)
{
    int wLen = MultiByteToWideChar(CP_ACP, 0, data, -1, nullptr, 0);
    wchar_t *wBuf = new wchar_t[wLen + 1];
    memset(wBuf, 0, sizeof(wchar_t) * wLen);
    MultiByteToWideChar(CP_ACP, 0, data, size, wBuf, wLen);

    int len = WideCharToMultiByte(CP_UTF8, 0, wBuf, -1, nullptr, 0, nullptr, nullptr);
    char *buf = new char[len + 1];
    memset(buf, 0, sizeof(char) * len);
    WideCharToMultiByte(CP_UTF8, 0, wBuf, wLen, buf, len, nullptr, nullptr);

    delete[] wBuf;

    if (pLen != nullptr)
    {
        *pLen = len - 1;
    }

    return buf;
}

static inline void freeStr(void *data)
{
    delete[] data;
}

static inline void freeBlob(void *data)
{
    delete[] data;
}

struct SqliteQuery
{
    HeapNode node;

    std::string sql;
    time_t useTime;

    sqlite3_stmt *stmt;
    int colSize;

    SqliteQuery() : useTime(0), stmt(nullptr), colSize(0)
    {
    }

    ~SqliteQuery()
    {
        if (stmt != nullptr)
        {
            sqlite3_finalize(stmt);
        }
    }

    SqliteQuery(const SqliteQuery &other) = delete;

    SqliteQuery &operator=(const SqliteQuery &other) = delete;
};

static bool heapCompare(const struct HeapNode *a, const struct HeapNode *b)
{
    SqliteQuery *nodeA = MEMBER_TO_TYPE(a, SqliteQuery, node);
    SqliteQuery *nodeB = MEMBER_TO_TYPE(b, SqliteQuery, node);

    return nodeA->useTime < nodeB->useTime;
}

struct SqliteConn::Impl
{
    char *path;
    sqlite3 *db;

    Heap queryHeap;
    std::mutex queryMutex;
    std::map<std::string, std::shared_ptr<SqliteQuery>> querys;
};

SqliteConn::SqliteConn(const char *path)
{
    std::call_once(g_sqliteOnceInit, sqliteOnceInit);

    m_impl = new Impl();
    m_impl->path = gb2312ToUtf8(path, (int)strlen(path), nullptr);
    m_impl->db = nullptr;

    heapInit(&m_impl->queryHeap);
}

SqliteConn::~SqliteConn()
{
    m_impl->querys.clear();

    if (m_impl->db != nullptr)
    {
        sqlite3_close_v2(m_impl->db);
        m_impl->db = nullptr;
    }

    delete[] m_impl->path;
    delete m_impl;
}

void SqliteConn::execSql(SqliteBinder *binder, OrmResult *result)
{
    int ret;
    // open db
    if (m_impl->db == nullptr)
    {
        ret = sqlite3_open_v2(m_impl->path, &m_impl->db, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr);
        if (ret != SQLITE_OK)
        {
            result->success = false;
            result->errMsg = sqlite3_errmsg(m_impl->db);
            return;
        }

        // wal
        ret = sqlite3_exec(m_impl->db, "PRAGMA journal_mode=WAL;", nullptr, nullptr, nullptr);
        if (ret != SQLITE_OK)
        {
            result->success = false;
            result->errMsg = sqlite3_errmsg(m_impl->db);
            return;
        }

        ret = sqlite3_busy_timeout(m_impl->db, 60 * 1000);
        if (ret != SQLITE_OK)
        {
            result->success = false;
            result->errMsg = sqlite3_errmsg(m_impl->db);
            return;
        }
    }

    // sql binder parse
    assert(!binder->m_sql.empty());
    if (binder->m_sql.back() != ';')
    {
        if (!binder->m_cond.empty())
        {
            binder->m_sql += " WHERE ";
            binder->m_sql += binder->m_cond;
        }

        if (binder->m_limit > 0)
        {
            binder->m_sql += " LIMIT ?";
            *binder << binder->m_limit;
        }

        if (binder->m_offset > 0)
        {
            binder->m_sql += " OFFSET ?";
            *binder << binder->m_offset;
        }

        if (!binder->m_orderby.empty())
        {
            binder->m_sql += " ORDER BY ";
            binder->m_sql += binder->m_orderby;
        }

        binder->m_sql.append(1, ';');
    }

    // find query
    auto query = getQuery(binder, result);
    if (query == nullptr)
    {
        return;
    }

    // bind param
    for (int i = 0; i < (int)binder->m_params.size(); i++)
    {
        auto &param = binder->m_params[i];
        switch (param.type)
        {
        case SQLITE_BINDER_TYPE_BOOL:
            ret = sqlite3_bind_int(query->stmt, i + 1, param.b);
            break;
        case SQLITE_BINDER_TYPE_INT8:
            ret = sqlite3_bind_int(query->stmt, i + 1, param.s8);
            break;
        case SQLITE_BINDER_TYPE_INT16:
            ret = sqlite3_bind_int(query->stmt, i + 1, param.s16);
            break;
        case SQLITE_BINDER_TYPE_INT32:
            ret = sqlite3_bind_int(query->stmt, i + 1, param.s32);
            break;
        case SQLITE_BINDER_TYPE_INT64:
            ret = sqlite3_bind_int64(query->stmt, i + 1, param.s64);
            break;
        case SQLITE_BINDER_TYPE_UINT8:
            ret = sqlite3_bind_int(query->stmt, i + 1, param.u8);
            break;
        case SQLITE_BINDER_TYPE_UINT16:
            ret = sqlite3_bind_int(query->stmt, i + 1, param.u16);
            break;
        case SQLITE_BINDER_TYPE_UINT32:
            ret = sqlite3_bind_int(query->stmt, i + 1, param.u32);
            break;
        case SQLITE_BINDER_TYPE_UINT64:
            ret = sqlite3_bind_int64(query->stmt, i + 1, param.u64);
            break;
        case SQLITE_BINDER_TYPE_FLOAT:
            ret = sqlite3_bind_double(query->stmt, i + 1, param.f);
            break;
        case SQLITE_BINDER_TYPE_DOUBLE:
            ret = sqlite3_bind_double(query->stmt, i + 1, param.d);
            break;
        case SQLITE_BINDER_TYPE_TEXT:
            if (param.len > 0)
            {
                param.data = gb2312ToUtf8((const char *)param.data, param.len, &param.len);
                ret = sqlite3_bind_text(query->stmt, i + 1, (const char *)param.data, param.len, freeStr);
            }
            else
            {
                ret = sqlite3_bind_text(query->stmt, i + 1, "", param.len, SQLITE_STATIC);
            }
            break;
        case SQLITE_BINDER_TYPE_BLOB:
            if (param.len > 0)
            {
                ret = sqlite3_bind_blob(query->stmt, i + 1, param.data, param.len, SQLITE_STATIC);
            }
            else
            {
                ret = sqlite3_bind_blob(query->stmt, i + 1, "", param.len, SQLITE_STATIC);
            }
            break;
        case SQLITE_BINDER_TYPE_TEXT_ARRAY:
            if (param.len > 0)
            {
                param.data = orm_val2blob(*(std::vector<std::string> *)param.data, &param.len);
                ret = sqlite3_bind_blob(query->stmt, i + 1, param.data, param.len, freeBlob);
            }
            else
            {
                ret = sqlite3_bind_blob(query->stmt, i + 1, "", param.len, SQLITE_STATIC);
            }
            break;
        case SQLITE_BINDER_TYPE_NULL:
            ret = sqlite3_bind_null(query->stmt, i + 1);
            break;
        default:
            abort();
            break;
        }

        if (ret != SQLITE_OK)
        {
            result->success = false;
            result->errMsg = sqlite3_errmsg(m_impl->db);

            sqlite3_reset(query->stmt);
            return;
        }
    }

    // step
    while ((ret = sqlite3_step(query->stmt)) == SQLITE_ROW)
    {
        OrmResultRow *row = new OrmResultRow();
        row->size = query->colSize;
        row->cols = new OrmResultCol[query->colSize];

        for (int i = 0; i < query->colSize; i++)
        {
            OrmResultCol &col = row->cols[i];
            switch (sqlite3_column_type(query->stmt, i))
            {
            case SQLITE_INTEGER:
                col.type = ORM_RESULT_TYPE_INTEGER;
                col.s64 = sqlite3_column_int64(query->stmt, i);
                break;
            case SQLITE_FLOAT:
                col.type = ORM_RESULT_TYPE_DOUBLE;
                col.d = sqlite3_column_double(query->stmt, i);
                break;
            case SQLITE3_TEXT:
                col.type = ORM_RESULT_TYPE_TEXT;
                col.len = sqlite3_column_bytes(query->stmt, i);
                if (col.len > 0)
                {
                    col.data = utf8ToGb2312((const char *)sqlite3_column_text(query->stmt, i), col.len, &col.len);
                }
                else
                {
                    col.data = nullptr;
                }
                break;
            case SQLITE_BLOB:
                col.type = ORM_RESULT_TYPE_BLOB;
                col.len = sqlite3_column_bytes(query->stmt, i);
                if (col.len > 0)
                {
                    col.data = new char[col.len];
                    memcpy_s(col.data, col.len, sqlite3_column_blob(query->stmt, i), col.len);
                }
                else
                {
                    col.data = nullptr;
                }
                break;
            case SQLITE_NULL:
                col.type = ORM_RESULT_TYPE_NULL;
                col.data = nullptr;
                break;
            default:
                abort();
                break;
            }
        }

        result->rows.emplace_back(row);
    }

    if (ret != SQLITE_DONE)
    {
        result->success = false;
        result->errMsg = sqlite3_errmsg(m_impl->db);

        return;
    }

    if (!sqlite3_stmt_readonly(query->stmt))
    {
        result->lastInsertId = sqlite3_last_insert_rowid(m_impl->db);
        result->affectedRows = sqlite3_changes(m_impl->db);
    }

    result->success = true;
}

std::shared_ptr<SqliteQuery> SqliteConn::getQuery(SqliteBinder *binder, OrmResult *result)
{
    std::unique_lock locker(m_impl->queryMutex);

    std::shared_ptr<SqliteQuery> query;
    if (auto it = m_impl->querys.find(binder->m_sql); it == m_impl->querys.end())
    {
        sqlite3_stmt *stmt = nullptr;
        auto ret = sqlite3_prepare_v2(m_impl->db, binder->m_sql.c_str(), -1, &stmt, nullptr);
        if (ret != SQLITE_OK)
        {
            result->success = false;
            result->errMsg = sqlite3_errmsg(m_impl->db);
            sqlite3_finalize(stmt);
        }
        else
        {
            query = std::make_shared<SqliteQuery>();

            query->stmt = stmt;
            query->colSize = sqlite3_column_count(stmt);

            query->sql = binder->m_sql;
            query->useTime = time(0);

            m_impl->querys.emplace(binder->m_sql, query);
            heapInsert(&m_impl->queryHeap, &query->node, heapCompare);
        }
    }
    else
    {
        query = it->second;
        query->useTime = time(0);

        heapRemove(&m_impl->queryHeap, &query->node, heapCompare);
        heapInsert(&m_impl->queryHeap, &query->node, heapCompare);

        // reset
        sqlite3_reset(query->stmt);
    }

    return query;
}

void SqliteConn::clearQuery()
{
    time_t curTime = time(0);

    std::unique_lock locker(m_impl->queryMutex);

    HeapNode *node;
    while ((node = heapMin(&m_impl->queryHeap)) != nullptr)
    {
        SqliteQuery *query = MEMBER_TO_TYPE(node, SqliteQuery, node);
        if (curTime - query->useTime < QUERY_CLEAR_TIME_OUT)
        {
            break;
        }

        heapRemove(&m_impl->queryHeap, &query->node, heapCompare);
        m_impl->querys.erase(query->sql);
    }
}
