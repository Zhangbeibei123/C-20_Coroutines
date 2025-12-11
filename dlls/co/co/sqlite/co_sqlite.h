#ifndef __CO_SQLITE_H__
#define __CO_SQLITE_H__

#include "orm/sqlite/sqlite_pool.h"

#include "../co_coroutine.h"

class CoSqliteTransaction
{
public:
    CoSqliteTransaction(const char *path) : m_transaction{path}
    {
    }

    auto execSql(SqliteBinder *binder)
    {
        struct Awaitable
        {
            LoopWorker worker;
            SqliteBinder *binder;
            SqliteTransaction *transaction;

            std::coroutine_handle<> handle;
            OrmResult result;

            Awaitable(SqliteBinder *binder, SqliteTransaction *transaction)
                : binder(binder), transaction(transaction)
            {
                assert(isLoopThread());
                loopWorkerInit(&worker, threadLoop());
            }

            ~Awaitable()
            {
                loopWorkerClose(&worker);
            }

            bool await_ready()
            {
                return false;
            }

            void await_suspend(std::coroutine_handle<> co_handle)
            {
                handle = co_handle;
                auto &loopCo = HandleTypeBase<void>::from_address(co_handle.address()).promise().loopCo;
                loopCo.childType = LOOP_CO_CHILD_TYPE_WORKER;
                loopCo.childAddress = &worker;
                transaction->execSql(&worker, binder, &result, callback);
            }

            OrmResult &&await_resume()
            {
                auto &loopCo = HandleTypeBase<void>::from_address(handle.address()).promise().loopCo;
                loopCo.childType = LOOP_CO_CHILD_TYPE_UNKNOWN;
                loopCo.childAddress = nullptr;

                if (loopCo.terminate)
                {
                    throw CoroutineInterruptException();
                }
                return std::move(result);
            }

            static void callback(OrmResult *result)
            {
                Awaitable *awt = MEMBER_TO_TYPE(result, Awaitable, result);
                awt->handle.resume();
            }
        };

        return Awaitable{binder, &m_transaction};
    }

    auto begin()
    {
        struct Awaitable
        {
            LoopWorker worker;
            SqliteTransaction *transaction;

            std::coroutine_handle<> handle;
            OrmResult result;

            Awaitable(SqliteTransaction *transaction)
                : transaction(transaction)
            {
                assert(isLoopThread());
                loopWorkerInit(&worker, threadLoop());
            }

            ~Awaitable()
            {
                loopWorkerClose(&worker);
            }

            bool await_ready()
            {
                return false;
            }

            void await_suspend(std::coroutine_handle<> co_handle)
            {
                handle = co_handle;
                auto &loopCo = HandleTypeBase<void>::from_address(co_handle.address()).promise().loopCo;
                loopCo.childType = LOOP_CO_CHILD_TYPE_WORKER;
                loopCo.childAddress = &worker;
                transaction->begin(&worker, &result, callback);
            }

            OrmResult &&await_resume()
            {
                auto &loopCo = HandleTypeBase<void>::from_address(handle.address()).promise().loopCo;
                loopCo.childType = LOOP_CO_CHILD_TYPE_UNKNOWN;
                loopCo.childAddress = nullptr;

                if (loopCo.terminate)
                {
                    throw CoroutineInterruptException();
                }
                return std::move(result);
            }

            static void callback(OrmResult *result)
            {
                Awaitable *awt = MEMBER_TO_TYPE(result, Awaitable, result);
                awt->handle.resume();
            }
        };

        return Awaitable{&m_transaction};
    }

    auto commit()
    {
        struct Awaitable
        {
            LoopWorker worker;
            SqliteTransaction *transaction;

            std::coroutine_handle<> handle;
            OrmResult result;

            Awaitable(SqliteTransaction *transaction)
                : transaction(transaction)
            {
                assert(isLoopThread());
                loopWorkerInit(&worker, threadLoop());
            }

            ~Awaitable()
            {
                loopWorkerClose(&worker);
            }

            bool await_ready()
            {
                return false;
            }

            void await_suspend(std::coroutine_handle<> co_handle)
            {
                handle = co_handle;
                auto &loopCo = HandleTypeBase<void>::from_address(co_handle.address()).promise().loopCo;
                loopCo.childType = LOOP_CO_CHILD_TYPE_WORKER;
                loopCo.childAddress = &worker;
                transaction->commit(&worker, &result, callback);
            }

            OrmResult &&await_resume()
            {
                auto &loopCo = HandleTypeBase<void>::from_address(handle.address()).promise().loopCo;
                loopCo.childType = LOOP_CO_CHILD_TYPE_UNKNOWN;
                loopCo.childAddress = nullptr;

                if (loopCo.terminate)
                {
                    throw CoroutineInterruptException();
                }
                return std::move(result);
            }

            static void callback(OrmResult *result)
            {
                Awaitable *awt = MEMBER_TO_TYPE(result, Awaitable, result);
                awt->handle.resume();
            }
        };

        return Awaitable{&m_transaction};
    }

    auto rollback()
    {
        struct Awaitable
        {
            LoopWorker worker;
            SqliteTransaction *transaction;

            std::coroutine_handle<> handle;
            OrmResult result;

            Awaitable(SqliteTransaction *transaction)
                : transaction(transaction)
            {
                assert(isLoopThread());
                loopWorkerInit(&worker, threadLoop());
            }

            ~Awaitable()
            {
                loopWorkerClose(&worker);
            }

            bool await_ready()
            {
                return false;
            }

            void await_suspend(std::coroutine_handle<> co_handle)
            {
                handle = co_handle;
                auto &loopCo = HandleTypeBase<void>::from_address(co_handle.address()).promise().loopCo;
                loopCo.childType = LOOP_CO_CHILD_TYPE_WORKER;
                loopCo.childAddress = &worker;
                transaction->rollback(&worker, &result, callback);
            }

            OrmResult &&await_resume()
            {
                auto &loopCo = HandleTypeBase<void>::from_address(handle.address()).promise().loopCo;
                loopCo.childType = LOOP_CO_CHILD_TYPE_UNKNOWN;
                loopCo.childAddress = nullptr;

                if (loopCo.terminate)
                {
                    throw CoroutineInterruptException();
                }
                return std::move(result);
            }

            static void callback(OrmResult *result)
            {
                Awaitable *awt = MEMBER_TO_TYPE(result, Awaitable, result);
                awt->handle.resume();
            }
        };

        return Awaitable{&m_transaction};
    }

private:
    SqliteTransaction m_transaction;
};

class CoSqlite
{
public:
    CoSqlite(const char *path) : m_pool(path)
    {
    }

    auto execSql(SqliteBinder *binder)
    {
        struct Awaitable
        {
            LoopWorker worker;
            SqliteBinder *binder;
            SqlitePool *pool;

            std::coroutine_handle<> handle;
            OrmResult result;

            Awaitable(SqliteBinder *binder, SqlitePool *pool)
                : binder(binder), pool(pool)
            {
                assert(isLoopThread());
                loopWorkerInit(&worker, threadLoop());
            }

            ~Awaitable()
            {
                loopWorkerClose(&worker);
            }

            bool await_ready()
            {
                return false;
            }

            void await_suspend(std::coroutine_handle<> co_handle)
            {
                handle = co_handle;
                auto &loopCo = HandleTypeBase<void>::from_address(co_handle.address()).promise().loopCo;
                loopCo.childType = LOOP_CO_CHILD_TYPE_WORKER;
                loopCo.childAddress = &worker;
                pool->execSql(&worker, binder, &result, callback);
            }

            OrmResult &&await_resume()
            {
                auto &loopCo = HandleTypeBase<void>::from_address(handle.address()).promise().loopCo;
                loopCo.childType = LOOP_CO_CHILD_TYPE_UNKNOWN;
                loopCo.childAddress = nullptr;

                if (loopCo.terminate)
                {
                    throw CoroutineInterruptException();
                }
                return std::move(result);
            }

            static void callback(OrmResult *result)
            {
                Awaitable *awt = MEMBER_TO_TYPE(result, Awaitable, result);
                awt->handle.resume();
            }
        };

        return Awaitable{binder, &m_pool};
    }

    auto transaction()
    {
        return CoSqliteTransaction(m_pool.path().c_str());
    }

private:
    SqlitePool m_pool;
};

static inline auto operator>>(SqliteBinder &&binder, CoSqlite *sqlite)
{
    return sqlite->execSql(&binder);
}

static inline auto operator>>(SqliteBinder &&binder, CoSqlite &sqlite)
{
    return sqlite.execSql(&binder);
}

static inline auto operator>>(SqliteBinder &binder, CoSqlite *sqlite)
{
    return sqlite->execSql(&binder);
}

static inline auto operator>>(SqliteBinder &binder, CoSqlite &sqlite)
{
    return sqlite.execSql(&binder);
}

static inline auto operator>>(SqliteBinder &&binder, CoSqliteTransaction *transaction)
{
    return transaction->execSql(&binder);
}

static inline auto operator>>(SqliteBinder &&binder, CoSqliteTransaction &transaction)
{
    return transaction.execSql(&binder);
}

static inline auto operator>>(SqliteBinder &binder, CoSqliteTransaction *transaction)
{
    return transaction->execSql(&binder);
}

static inline auto operator>>(SqliteBinder &binder, CoSqliteTransaction &transaction)
{
    return transaction.execSql(&binder);
}

#endif // __CO_SQLITE_H__
