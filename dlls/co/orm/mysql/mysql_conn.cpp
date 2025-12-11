#include "mysql_conn.h"
#include "mysql.h"

#include "dllist.h"
#include "heap.h"
#include "defer.h"

#include <mutex>
#include <map>

constexpr auto QUERY_CLEAR_TIME_OUT = 2 * 60;

struct MysqlQuery
{
    HeapNode node;

    std::string sql;
    time_t useTime;
    MYSQL_STMT *stmt;

    uint32_t paramSize;
    MYSQL_BIND *params;

    unsigned int colSize;
    MYSQL_BIND *cols;
    unsigned long *colLens;

    bool init;

    MysqlQuery()
        : useTime(0), stmt(nullptr),
          paramSize(0), params(nullptr),
          colSize(0), cols(nullptr), colLens(nullptr), init(false)
    {
    }

    ~MysqlQuery()
    {
        // free param
        if (params != nullptr)
        {
            delete[] params;
            params = nullptr;
        }

        if (cols != nullptr)
        {
            for (unsigned int i = 0; i < colSize; i++)
            {
                if (cols[i].buffer != nullptr)
                {
                    delete[] cols[i].buffer;
                    cols[i].buffer = nullptr;
                }
            }

            delete[] cols;
            cols = nullptr;
        }

        if (colLens != nullptr)
        {
            delete[] colLens;
            colLens = nullptr;
        }

        if (stmt != nullptr)
        {
            mysql_stmt_close(stmt);
            stmt = nullptr;
        }
    }

    MysqlQuery(const MysqlQuery &other) = delete;

    MysqlQuery &operator=(const MysqlQuery &other) = delete;
};

static bool heapCompare(const struct HeapNode *a, const struct HeapNode *b)
{
    MysqlQuery *nodeA = MEMBER_TO_TYPE(a, MysqlQuery, node);
    MysqlQuery *nodeB = MEMBER_TO_TYPE(b, MysqlQuery, node);

    return nodeA->useTime < nodeB->useTime;
}

struct MysqlConn::Impl
{
    std::mutex mutex;
    std::string host;
    std::string user;
    std::string pwd;
    std::string db;
    unsigned int port;

    MYSQL *conn;
    bool autoCommit;

    Heap queryHeap;
    std::mutex queryMutex;
    std::map<std::string_view, std::shared_ptr<MysqlQuery>> querys;
};

MysqlConn::MysqlConn(const char *host, const char *user, const char *pwd, const char *db, unsigned int port, bool autoCommit)
{
    m_impl = new Impl();
    m_impl->host = host;
    m_impl->user = user;
    m_impl->pwd = pwd;
    m_impl->db = db;
    m_impl->port = port;

    m_impl->conn = nullptr;
    m_impl->autoCommit = autoCommit;

    heapInit(&m_impl->queryHeap);
}

MysqlConn::~MysqlConn()
{
    m_impl->querys.clear();

    if (m_impl->conn != nullptr)
    {
        mysql_close(m_impl->conn);
        m_impl->conn = nullptr;
    }

    delete m_impl;
}

#define CONN_ERR(_conn)                   \
    result->success = false;              \
    result->errCode = mysql_errno(_conn); \
    result->errMsg = mysql_error(_conn)

#define STMT_ERR(_stmt)                        \
    result->success = false;                   \
    result->errCode = mysql_stmt_errno(_stmt); \
    result->errMsg = mysql_stmt_error(_stmt)

// 执行 SQL 语句并获取结果（绑定参数 + 执行 + 绑定结果 + 结果读取）
void MysqlConn::exeSql(MysqlBinder *binder, OrmResult *result)
{
    // // 检查数据库连接是否可用（不可用则返回）
    if (!checkConnection(result))
    {
        return;
    }

    // // 根据绑定器生成查询对象
    auto query = getQuery(binder, result);
    if (query == nullptr)
    {
        return;
    }

    // --------------------------- 绑定参数（prepare语句） ---------------------------m
    assert(query->paramSize == binder->m_params.size());
    for (uint32_t i = 0; i < query->paramSize; i++)
    {
        auto bind = query->params + i;
        memset(bind, 0, sizeof(*bind));

        auto &param = binder->m_params[i];
        if (param.data == nullptr)
        {
            bind->buffer_type = MYSQL_TYPE_NULL;
            continue;
        }

        bind->buffer = (void *)param.data;
        bind->length = &param.len;
        switch (param.type)
        {
        case MYSQL_BINDER_TYPE_BOOL:
        case MYSQL_BINDER_TYPE_INT8:
            bind->buffer_type = MYSQL_TYPE_TINY;
            break;
        case MYSQL_BINDER_TYPE_INT16:
            bind->buffer_type = MYSQL_TYPE_SHORT;
            break;
        case MYSQL_BINDER_TYPE_INT32:
            bind->buffer_type = MYSQL_TYPE_LONG;
            break;
        case MYSQL_BINDER_TYPE_INT64:
            bind->buffer_type = MYSQL_TYPE_LONGLONG;
            break;
        case MYSQL_BINDER_TYPE_UINT8:
            bind->buffer_type = MYSQL_TYPE_TINY;
            bind->is_unsigned = true;
            break;
        case MYSQL_BINDER_TYPE_UINT16:
            bind->buffer_type = MYSQL_TYPE_SHORT;
            bind->is_unsigned = true;
            break;
        case MYSQL_BINDER_TYPE_UINT32:
            bind->buffer_type = MYSQL_TYPE_LONG;
            bind->is_unsigned = true;
            break;
        case MYSQL_BINDER_TYPE_UINT64:
            bind->buffer_type = MYSQL_TYPE_LONGLONG;
            bind->is_unsigned = true;
            break;
        case MYSQL_BINDER_TYPE_FLOAT:
            bind->buffer_type = MYSQL_TYPE_FLOAT;
            break;
        case MYSQL_BINDER_TYPE_DOUBLE:
            bind->buffer_type = MYSQL_TYPE_DOUBLE;
            break;
        case MYSQL_BINDER_TYPE_TEXT:
            bind->buffer_type = MYSQL_TYPE_STRING;
            bind->buffer_length = param.len;
            break;
        case MYSQL_BINDER_TYPE_BLOB:
            bind->buffer_type = MYSQL_TYPE_BLOB;
            bind->buffer_length = param.len;
            break;
        default:
            assert(false);
            break;
        }
    }

    // 若存在参数，则绑定参数到语句句柄
    if (query->paramSize > 0)
    {
        if (mysql_stmt_bind_param(query->stmt, query->params))
        {
            STMT_ERR(query->stmt);
            return;
        }
    }

    // --------------------------- 执行 SQL 语句 ---------------------------
    if (mysql_stmt_execute(query->stmt))
    {
        STMT_ERR(query->stmt);
        return;
    }

    // --------------------------- 绑定结果列结构体 ---------------------------
    if (!query->init)
    {
        auto meta = mysql_stmt_result_metadata(query->stmt);
        if (meta == nullptr)
        {
            query->init = true;
            result->success = true;
            return;
        }
        defer(mysql_free_result(meta););

        query->colSize = mysql_num_fields(meta);
        if (query->colSize == 0)
        {
            query->init = true;
            result->success = true;
            return;
        }

        query->cols = new MYSQL_BIND[query->colSize]{0};
        query->colLens = new unsigned long[query->colSize]{0};

        for (unsigned int i = 0; i < query->colSize; i++)
        {
            MYSQL_FIELD *field = mysql_fetch_field_direct(meta, i);
            MYSQL_BIND *col = query->cols + i;
            memset(col, 0, sizeof(*col));
            col->buffer_type = field->type;
            col->length = query->colLens + i;

            switch (field->type)
            {
            case MYSQL_TYPE_TINY:
                col->buffer = new char;
                break;
            case MYSQL_TYPE_SHORT:
                col->buffer = new short;
                break;
            case MYSQL_TYPE_INT24:
            case MYSQL_TYPE_LONG:
                col->buffer = new int;
                break;
            case MYSQL_TYPE_LONGLONG:
                col->buffer = new long long int;
                break;
            case MYSQL_TYPE_FLOAT:
                col->buffer = new float;
                break;
            case MYSQL_TYPE_DOUBLE:
                col->buffer = new double;
                break;
            default:
                break;
            }
        }

        // bind result
        if (mysql_stmt_bind_result(query->stmt, query->cols))
        {
            STMT_ERR(query->stmt);
            return;
        }

        // init success
        query->init = true;
    }

    if (query->colSize == 0)
    {
        // no cols
        result->success = true;
        return;
    }

    if (mysql_stmt_store_result(query->stmt))
    {
        STMT_ERR(query->stmt);
        return;
    }

    // --------------------------- 读取结果集 ---------------------------
    do
    {
        memset(query->colLens, 0, sizeof(*query->colLens) * query->colSize);
        int status = mysql_stmt_fetch(query->stmt);
        if (status == 1)
        {
            STMT_ERR(query->stmt);
            return;
        }

        if (status == MYSQL_NO_DATA)
        {
            break;
        }

        OrmResultRow *row = new OrmResultRow();
        row->size = query->colSize;
        row->cols = new OrmResultCol[row->size];

        // 遍历每列，将值解析到 OrmResultRow 中
        for (unsigned int i = 0; i < query->colSize; i++)
        {
            OrmResultCol *col = row->cols + i;
            MYSQL_BIND *bind = query->cols + i;
            switch (bind->buffer_type)
            {
            case MYSQL_TYPE_TINY:
                col->type = ORM_RESULT_TYPE_INTEGER;
                if (bind->is_unsigned)
                {
                    col->u64 = *(unsigned char *)bind->buffer;
                }
                else
                {
                    col->s64 = *(char *)bind->buffer;
                }
                break;
            case MYSQL_TYPE_SHORT:
                col->type = ORM_RESULT_TYPE_INTEGER;
                if (bind->is_unsigned)
                {
                    col->u64 = *(unsigned short *)bind->buffer;
                }
                else
                {
                    col->s64 = *(short *)bind->buffer;
                }
                break;
            case MYSQL_TYPE_INT24:
            case MYSQL_TYPE_LONG:
                col->type = ORM_RESULT_TYPE_INTEGER;
                if (bind->is_unsigned)
                {
                    col->u64 = *(unsigned int *)bind->buffer;
                }
                else
                {
                    col->s64 = *(int *)bind->buffer;
                }
                break;
            case MYSQL_TYPE_LONGLONG:
                col->type = ORM_RESULT_TYPE_INTEGER;
                if (bind->is_unsigned)
                {
                    col->u64 = *(unsigned long long int *)bind->buffer;
                }
                else
                {
                    col->s64 = *(long long int *)bind->buffer;
                }
                break;
            case MYSQL_TYPE_FLOAT:
                col->type = ORM_RESULT_TYPE_DOUBLE;
                col->d = *(float *)bind->buffer;
                break;
            case MYSQL_TYPE_NEWDECIMAL:
            case MYSQL_TYPE_DECIMAL:
            {
                col->type = ORM_RESULT_TYPE_DOUBLE;
                col->len = query->colLens[i];
                if (col->len > 0)
                {
                    auto data = new char[col->len + 1]{0};
                    bind->buffer = data;
                    bind->buffer_length = col->len;
                    mysql_stmt_fetch_column(query->stmt, bind, i, 0);
                    bind->buffer = nullptr;

                    col->d = std::strtod(data, nullptr);
                    delete[] data;
                }
                else
                {
                    col->d = double(0);
                }
            }
            break;
            case MYSQL_TYPE_DOUBLE:
                col->type = ORM_RESULT_TYPE_DOUBLE;
                col->d = *(double *)bind->buffer;
                break;
            case MYSQL_TYPE_STRING:
            case MYSQL_TYPE_VAR_STRING:
                col->type = ORM_RESULT_TYPE_TEXT;
                col->len = query->colLens[i];
                if (col->len > 0)
                {
                    col->data = new char[col->len + 1]{0};
                    bind->buffer = col->data;
                    bind->buffer_length = col->len;
                    mysql_stmt_fetch_column(query->stmt, bind, i, 0);
                    bind->buffer = nullptr;
                }
                else
                {
                    col->data = nullptr;
                    col->d = 0;
                }
                break;
            case MYSQL_TYPE_TINY_BLOB:
            case MYSQL_TYPE_BLOB:
            case MYSQL_TYPE_MEDIUM_BLOB:
            case MYSQL_TYPE_LONG_BLOB:
                col->type = ORM_RESULT_TYPE_BLOB;
                col->len = query->colLens[i];
                if (col->len > 0)
                {
                    col->data = new char[col->len]{0};
                    bind->buffer = col->data;
                    bind->buffer_length = col->len;
                    mysql_stmt_fetch_column(query->stmt, bind, i, 0);
                    bind->buffer = nullptr;
                }
                else
                {
                    col->data = nullptr;
                }
                break;
            default:
                // no support type
                abort();
                break;
            }
        }

        result->rows.emplace_back(row);
    } while (true);

    // --------------------------- 设置执行结果状态 ---------------------------
    result->success = true;
    result->affectedRows = mysql_stmt_affected_rows(query->stmt);
    result->lastInsertId = mysql_stmt_insert_id(query->stmt);
}

void MysqlConn::commit(OrmResult *result)
{
    if (!checkConnection(result))
    {
        return;
    }

    if (mysql_commit(m_impl->conn))
    {
        CONN_ERR(m_impl->conn);
        return;
    }

    result->success = true;
}

void MysqlConn::rollback(OrmResult *result)
{
    if (!checkConnection(result))
    {
        return;
    }

    if (mysql_rollback(m_impl->conn))
    {
        CONN_ERR(m_impl->conn);
        return;
    }

    result->success = true;
}

bool MysqlConn::checkConnection(OrmResult *result)
{
    std::unique_lock locker(m_impl->mutex);

    if (m_impl->conn == nullptr)
    {
        if (m_impl->conn != nullptr)
        {
            return true;
        }

        MYSQL *conn = mysql_init(nullptr);
        if (conn == nullptr)
        {
            result->success = false;
            result->errCode = -1;
            result->errMsg = "Out of memory!";
            return false;
        }

        if (mysql_set_character_set(conn, "gbk"))
        {
            CONN_ERR(conn);

            mysql_close(conn);
            return false;
        }

        if (mysql_real_connect(conn, m_impl->host.c_str(), m_impl->user.c_str(), m_impl->pwd.c_str(),
                               m_impl->db.c_str(), m_impl->port, nullptr, 0) == nullptr)
        {
            CONN_ERR(conn);

            mysql_close(conn);
            return false;
        }

        if (mysql_autocommit(conn, m_impl->autoCommit))
        {
            CONN_ERR(conn);

            mysql_close(conn);
            return false;
        }

        m_impl->conn = conn;
        return true;
    }

    if (mysql_ping(m_impl->conn))
    {
        mysql_close(m_impl->conn);
        m_impl->conn = nullptr;
        m_impl->querys.clear();

        MYSQL *conn = mysql_init(nullptr);
        if (conn == nullptr)
        {
            result->success = false;
            result->errCode = -1;
            result->errMsg = "Out of memory!";
            return false;
        }

        if (mysql_set_character_set(conn, "gbk"))
        {
            CONN_ERR(conn);

            mysql_close(conn);
            return false;
        }

        if (mysql_real_connect(conn, m_impl->host.c_str(), m_impl->user.c_str(), m_impl->pwd.c_str(),
                               m_impl->db.c_str(), m_impl->port, nullptr, 0) == nullptr)
        {
            CONN_ERR(conn);
            return false;
        }

        if (mysql_autocommit(conn, m_impl->autoCommit))
        {
            CONN_ERR(conn);
            return false;
        }

        m_impl->conn = conn;
    }

    return true;
}

std::shared_ptr<struct MysqlQuery> MysqlConn::getQuery(MysqlBinder *binder, OrmResult *result)
{
    std::unique_lock locker(m_impl->queryMutex);

    auto it = m_impl->querys.find(binder->m_sql);
    if (it == m_impl->querys.end())
    {
        // new stmt
        MYSQL_STMT *stmt = mysql_stmt_init(m_impl->conn);
        if (stmt == nullptr)
        {
            CONN_ERR(m_impl->conn);
            return {};
        }

        // prepare
        if (mysql_stmt_prepare(stmt, binder->m_sql.data(), (unsigned long)binder->m_sql.size()))
        {
            STMT_ERR(stmt);

            // free stmt
            mysql_stmt_close(stmt);
            return {};
        }

        auto query = std::make_shared<MysqlQuery>();
        query->stmt = stmt;
        query->paramSize = mysql_stmt_param_count(stmt);

        if (query->paramSize > 0)
        {
            query->params = new MYSQL_BIND[query->paramSize];
        }

        query->sql = binder->m_sql;
        query->useTime = time(0);

        if (binder->m_reuse)
        {
            m_impl->querys.emplace(query->sql, query);
            heapInsert(&m_impl->queryHeap, &query->node, heapCompare);
        }

        return query;
    }
    else
    {
        auto query = it->second;
        query->useTime = time(0);

        heapRemove(&m_impl->queryHeap, &query->node, heapCompare);
        heapInsert(&m_impl->queryHeap, &query->node, heapCompare);

        return query;
    }
}

void MysqlConn::clearQuery()
{
    time_t curTime = time(0);

    std::unique_lock locker(m_impl->queryMutex);

    HeapNode *node;
    while ((node = heapMin(&m_impl->queryHeap)) != nullptr)
    {
        MysqlQuery *query = MEMBER_TO_TYPE(node, MysqlQuery, node);
        if (curTime - query->useTime < QUERY_CLEAR_TIME_OUT)
        {
            break;
        }

        heapRemove(&m_impl->queryHeap, &query->node, heapCompare);
        m_impl->querys.erase(query->sql);
    }
}
