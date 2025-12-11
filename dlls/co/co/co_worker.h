#ifndef __CO_WORKER_H__
#define __CO_WORKER_H__

#include "../loop/loop.h"
#include "co_coroutine.h"

#include <tuple>
#include <exception>

template <typename T, typename F, typename... Args>
struct CoWorker
{
    struct worker_novoid
    {
        std::coroutine_handle<> handle;
        std::exception_ptr expr;
        T value{};
    };

    struct worker_void
    {
        std::coroutine_handle<> handle;
        std::exception_ptr expr;
    };

    LoopWorker worker; // null

    WorkerQueue *queue; // null head
    WorkerExecutor *executor; 

    F f; // add
    std::tuple<Args...> args; // x, y

    using value_type = std::conditional_t<std::is_void_v<T>, worker_void, worker_novoid>;
    value_type value; // ???

    // 空的head，excutor, add, (x,y)
    CoWorker(WorkerQueue *queue, WorkerExecutor *executor, F f, std::tuple<Args...> args)
        : queue{queue}, executor{executor},
          f{std::move(f)}, args{std::move(args)}
    {
        assert(isLoopThread());
        loopWorkerInit(&worker, threadLoop());
    }

    ~CoWorker()
    {
        loopWorkerClose(&worker);
    }

    bool await_ready()
    {
        return false;
    }

    bool await_suspend(std::coroutine_handle<> co_handle)
    {
        value.handle = co_handle;
        auto &loopCo = HandleTypeBase<void>::from_address(co_handle.address()).promise().loopCo;
        loopCo.childType = LOOP_CO_CHILD_TYPE_WORKER;
        loopCo.childAddress = &worker;

        // null, excutor， null head， work(add(x+y)), done(..resume)
        loopWorkerStart(&worker, executor, queue, work, done);
        return true;
    }

    decltype(auto) await_resume()
    {
        auto &loopCo = HandleTypeBase<void>::from_address(value.handle.address()).promise().loopCo;
        loopCo.childType = LOOP_CO_CHILD_TYPE_UNKNOWN;
        loopCo.childAddress = nullptr;

        if (loopCo.terminate)
        {
            throw CoroutineInterruptException();
        }

        if (value.expr)
        {
            std::rethrow_exception(value.expr);
        }

        if constexpr (std::is_void_v<T>)
        {
            return;
        }
        else
        {
            return std::move(value.value);
        }
    }

    // 让threadpool去执行的真正的函数 ps： add(x+y)
    static void work(LoopWorker *worker)
    {
        CoWorker *w = MEMBER_TO_TYPE(worker, CoWorker, worker);
        try
        {
            if constexpr (std::is_void_v<T>)
            {
                // add(x,y)
                std::apply(std::move(w->f), std::move(w->args));
            }
            else
            {
                // res = add(x+y) , w->value.value = res
                w->value.value = std::apply(std::move(w->f), std::move(w->args));
            }
        }
        catch (...)
        {
            w->value.expr = std::current_exception();
        }
    }

    // threadpool complete task, 后续的操作
    static void done(LoopWorker *worker, int error)
    {
        errno = error;
        CoWorker *w = MEMBER_TO_TYPE(worker, CoWorker, worker);
        w->value.handle.resume();
    }
};

// WorkerQueue queue;
//eg: co_await co_async(queue, func1, x1, x2);
//    co_await co_async(queue, func2, y1, y2);

// node(queue)->func1->func2
template <typename F, typename... Args>
static inline auto co_async(WorkerQueue *queue, F f, Args... args)
{
    using RetType = decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)));
    return CoWorker<RetType, F, Args...>(queue, WorkerGlobal::getAsyncWorkerExecutor(), std::move(f), std::make_tuple(std::move(args)...));
}


// co_await co_async_direct(add, x, y);

// node(queue) -> func1
template <typename F, typename... Args>
static inline auto co_async_direct(F f, Args... args)
{
    static WorkerQueue queue; // 空头节点，节点后挂载的是loopworker(需要线程池执行的函数)
    using RetType = decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)));
    // RetType = add(x+y)
    return CoWorker<RetType, F, Args...>(&queue, WorkerGlobal::getAsyncWorkerExecutor(), std::move(f), std::make_tuple(std::move(args)...));
}

template <typename F, typename... Args>
static inline auto coro_async(WorkerQueue *queue, F f, Args... args) -> Coroutine<decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)))>
{
    co_return co_await co_async(queue, std::move(f), std::move(args)...);
}

template <typename F, typename... Args>
static inline auto coro_async_direct(F f, Args... args) -> Coroutine<decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)))>
{
    static WorkerQueue queue;
    co_return co_await co_async(&queue, std::move(f), std::move(args)...);
}

// queue -> func1 -> func2
template <typename F, typename... Args>
static inline auto co_sync(WorkerQueue *queue, F f, Args... args)
{
    using RetType = decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)));
    return CoWorker<RetType, F, Args...>(queue, WorkerGlobal::getSyncWorkerExecutor(), std::move(f), std::make_tuple(std::move(args)...));
}

// node -> func1
template <typename F, typename... Args>
static inline auto co_sync_direct(F f, Args... args)
{
    static WorkerQueue queue;
    using RetType = decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)));
    return CoWorker<RetType, F, Args...>(&queue, WorkerGlobal::getSyncWorkerExecutor(), std::move(f), std::make_tuple(std::move(args)...));
}

template <typename F, typename... Args>
static inline auto coro_sync(WorkerQueue *queue, F f, Args... args) -> Coroutine<decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)))>
{
    co_return co_await co_sync(queue, std::move(f), std::move(args)...);
}

template <typename F, typename... Args>
static inline auto coro_sync_direct(F f, Args... args) -> Coroutine<decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)))>
{
    static WorkerQueue queue;
    co_return co_await co_sync(&queue, std::move(f), std::move(args)...);
}

template <typename F, typename... Args>
static inline auto co_async(WorkerExecutor *executor, WorkerQueue *queue, F f, Args... args)
{
    using RetType = decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)));
    return CoWorker<RetType, F, Args...>(queue, executor, std::move(f), std::make_tuple(std::move(args)...));
}

template <typename F, typename... Args>
static inline auto co_async_direct(WorkerExecutor *executor, F f, Args... args)
{
    static WorkerQueue queue;
    using RetType = decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)));
    return CoWorker<RetType, F, Args...>(&queue, executor, std::move(f), std::make_tuple(std::move(args)...));
}

template <typename F, typename... Args>
static inline auto coro_async(WorkerExecutor *executor,WorkerQueue *queue, F f, Args... args) -> Coroutine<decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)))>
{
    co_return co_await co_async(executor, queue, std::move(f), std::move(args)...);
}

template <typename F, typename... Args>
static inline auto coro_async_direct(WorkerExecutor *executor,F f, Args... args) -> Coroutine<decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)))>
{
    static WorkerQueue queue;
    co_return co_await co_async(executor, &queue, std::move(f), std::move(args)...);
}


// node -> func1-> func2
template <typename F, typename... Args>
static inline auto co_sync(WorkerExecutor *executor,WorkerQueue *queue, F f, Args... args)
{
    using RetType = decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)));
    return CoWorker<RetType, F, Args...>(queue, executor, std::move(f), std::make_tuple(std::move(args)...));
}

template <typename F, typename... Args>
static inline auto co_sync_direct(WorkerExecutor *executor,F f, Args... args)
{
    static WorkerQueue queue;
    using RetType = decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)));
    return CoWorker<RetType, F, Args...>(&queue, executor, std::move(f), std::make_tuple(std::move(args)...));
}

template <typename F, typename... Args>
static inline auto coro_sync(WorkerExecutor *executor,WorkerQueue *queue, F f, Args... args) -> Coroutine<decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)))>
{
    co_return co_await co_sync(executor, std::move(f), std::move(args)...);
}

template <typename F, typename... Args>
static inline auto coro_sync_direct(WorkerExecutor *executor,F f, Args... args) -> Coroutine<decltype(std::apply(std::move(f), std::make_tuple(std::move(args)...)))>
{
    static WorkerQueue queue;
    co_return co_await co_sync(executor, &queue, std::move(f), std::move(args)...);
}



#endif // __CO_WORKER_H__
