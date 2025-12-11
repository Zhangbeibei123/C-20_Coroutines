#ifndef __CO_MYSQL_H__
#define __CO_MYSQL_H__

#include "orm/mysql/mysql_pool.h"

#include "../co_coroutine.h"

class CoMysqlTransaction
{
public:
    CoMysqlTransaction(MysqlPool *pool) : m_transaction{pool}
    {
    }

    auto execSql(MysqlBinder *binder)
    {
        struct Awaitable
        {
            LoopWorker worker;
            MysqlBinder *binder;
            MysqlTransaction *transaction;

            std::coroutine_handle<> handle;
            OrmResult result;

            Awaitable(MysqlBinder *binder, MysqlTransaction *transaction)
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
                Awaitable *await = MEMBER_TO_TYPE(result, Awaitable, result);
                await->handle.resume();
            }
        };

        return Awaitable{binder, &m_transaction};
    };

    auto begin()
    {
        struct Awaitable
        {
            LoopWorker worker;
            MysqlTransaction *transaction;

            std::coroutine_handle<> handle;
            OrmResult result;

            Awaitable(MysqlTransaction *transaction) : transaction(transaction)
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
                Awaitable *await = MEMBER_TO_TYPE(result, Awaitable, result);
                await->handle.resume();
            }
        };

        return Awaitable{&m_transaction};
    }

    auto commit()
    {
        struct Awaitable
        {
            LoopWorker worker;
            MysqlTransaction *transaction;

            std::coroutine_handle<> handle;
            OrmResult result;
            Awaitable(MysqlTransaction *transaction)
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
                Awaitable *await = MEMBER_TO_TYPE(result, Awaitable, result);
                await->handle.resume();
            }
        };

        return Awaitable{&m_transaction};
    }

    auto rollback()
    {
        struct Awaitable
        {
            LoopWorker worker;
            MysqlTransaction *transaction;

            std::coroutine_handle<> handle;
            OrmResult result;
            Awaitable(MysqlTransaction *transaction)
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
                Awaitable *await = MEMBER_TO_TYPE(result, Awaitable, result);
                await->handle.resume();
            }
        };

        return Awaitable{&m_transaction};
    }

private:
    MysqlTransaction m_transaction;
};

class CoMysql
{
public:
    CoMysql(const char *host, const char *user, const char *pwd, const char *db, unsigned int port) : m_pool(host, user, pwd, db, port)
    {
    }

    // co_await coMsql->exeSql(binder)
    auto execSql(MysqlBinder *binder)
    {
        struct Awaitable
        {
            LoopWorker worker;
            MysqlBinder *binder;
            MysqlPool *pool;

            std::coroutine_handle<> handle;
            OrmResult result;
            Awaitable(MysqlBinder *binder, MysqlPool *pool)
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
                Awaitable *await = MEMBER_TO_TYPE(result, Awaitable, result);
                await->handle.resume();
            }
        };

        return Awaitable{binder, &m_pool};
    }

    auto transaction()
    {
        return CoMysqlTransaction(&m_pool);
    }

private:
    MysqlPool m_pool;
};

static inline auto operator>>(MysqlBinder &&binder, CoMysql *sqlite)
{
    return sqlite->execSql(&binder);
}

static inline auto operator>>(MysqlBinder &&binder, CoMysql &sqlite)
{
    return sqlite.execSql(&binder);
}

static inline auto operator>>(MysqlBinder &binder, CoMysql *sqlite)
{
    return sqlite->execSql(&binder);
}

static inline auto operator>>(MysqlBinder &binder, CoMysql &sqlite)
{
    return sqlite.execSql(&binder);
}

static inline auto operator>>(MysqlBinder &&binder, CoMysqlTransaction *transaction)
{
    return transaction->execSql(&binder);
}

static inline auto operator>>(MysqlBinder &&binder, CoMysqlTransaction &transaction)
{
    return transaction.execSql(&binder);
}

static inline auto operator>>(MysqlBinder &binder, CoMysqlTransaction *transaction)
{
    return transaction->execSql(&binder);
}

static inline auto operator>>(MysqlBinder &binder, CoMysqlTransaction &transaction)
{
    return transaction.execSql(&binder);
}

#endif // __CO_MYSQL_H__
