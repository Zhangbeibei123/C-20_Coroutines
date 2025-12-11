#ifndef __CO_COROUTINE_H__
#define __CO_COROUTINE_H__

#include <iostream>

#include "loop/loop.h"

#include "utils/trace_utils.h"

class CoroutineInterruptException : public std::exception
{
};

template <typename T>
struct Coroutine;

template <typename T>
struct PromiseTypeBase;

template <typename T>
struct PromiseTypeNoVoid;

template <typename T>
struct PromiseTypeVoid;

template <typename T>
using PromiseType = std::conditional_t<std::is_void_v<T>, PromiseTypeVoid<T>, PromiseTypeNoVoid<T>>;

template <typename T>
using HandleType = std::coroutine_handle<PromiseType<T>>;

template <typename T>
using HandleTypeBase = std::coroutine_handle<PromiseTypeBase<T>>;

template <typename T>
struct PromiseTypeBase
{
    LoopCo loopCo;

    auto get_return_object(const std::source_location &location = std::source_location::current())
    {
        assert(isLoopThread());

        auto handle = HandleType<T>::from_promise(static_cast<PromiseType<T> &>(*this));
        loopCoInit(&loopCo, threadLoop(), handle, location);

        return Coroutine<T>{handle};
    }

    auto initial_suspend()
    {
        return std::suspend_never{};
    }

    auto final_suspend() noexcept
    {
        struct Awaitable
        {
            bool await_ready() noexcept
            {
                return false;
            }

            auto await_suspend(HandleType<T> co_handle) noexcept
            {
                auto parent = co_handle.promise().loopCo.parent_handle;
                loopCoClose(&co_handle.promise().loopCo);

#if __has_include(<coroutine>)
                return parent ? parent : std::noop_coroutine();
#else
                if (parent)
                {
                    parent.resume();
                }
#endif
            }

            void await_resume() noexcept
            {
            }
        };

        return Awaitable{};
    }

    void unhandled_exception()
    {
        if (!loopCo.terminate)
        {
            try
            {
                std::rethrow_exception(std::current_exception());
            }
            catch (std::exception &e)
            {
                std::string errLog;
                errLog += "协程异常! errMsg: ";
                errLog += e.what();
                errLog += "\n";
                errLog += BackTrace::buildBacktrace();

                std::cout << errLog << std::endl;
            }
            catch (...)
            {
                std::string errLog;
                errLog += "未知的异常!\n";
                errLog += BackTrace::buildBacktrace();

                std::cout << errLog << std::endl;
            }
        }
    }
};

template <typename T>
struct PromiseTypeNoVoid : public PromiseTypeBase<T>
{
    T value;

    void return_value(T v)
    {
        value = std::move(v);
    }
};

template <typename T>
struct PromiseTypeVoid : public PromiseTypeBase<T>
{
    void return_void()
    {
    }
};

template <typename T>
struct Coroutine
{
    using promise_type = PromiseType<T>;

    Coroutine(HandleType<T> h) : handle{ h }
    {
    }

    ~Coroutine()
    {
        if (handle)
        {
            loopCoClose(&handle.promise().loopCo);
        }
    }

    Coroutine(const Coroutine &) = delete;

    Coroutine &operator=(const Coroutine &) = delete;

    Coroutine(Coroutine &&other) noexcept : handle{ other.handle }
    {
        other.handle = nullptr;
    }

    Coroutine &operator=(Coroutine &&other) noexcept
    {
        if (this == &other)
        {
            return *this;
        }

        handle = other.handle;
        other.handle = nullptr;

        return *this;
    }

    void terminate()
    {
        if (!handle.done())
        {
            auto &loopCo = HandleTypeBase<void>::from_address(handle.address()).promise().loopCo;
            loopCoTerminate(&loopCo);

            while (!handle.done())
            {
                loopRunTimeout(loopCo.loop, 3000);
            }
        }
    }

    bool await_ready()
    {
        return handle.done();
    }

    void await_suspend(std::coroutine_handle<> co_handle)
    {
        handle.promise().loopCo.parent_handle = co_handle;

        auto &loopCo = HandleTypeBase<void>::from_address(co_handle.address()).promise().loopCo;
        loopCo.childType = LOOP_CO_CHILD_TYPE_HANDLE;
        loopCo.childAddress = handle.address();
    }

    decltype(auto) await_resume()
    {
        auto &loopCo = handle.promise().loopCo;
        if (loopCo.terminate)
        {
            throw CoroutineInterruptException();
        }

        if constexpr (std::is_void_v<T>)
        {
            return;
        }
        else
        {
            return std::move(handle.promise().value);
        }
    }

    HandleType<T> handle;
};


template <typename T>
struct TempCoroutine
{
    TempCoroutine(HandleType<T> h) :handle(h)
    {
    }

    ~TempCoroutine()
    {
        if (handle)
        {
            auto &loopCo = handle.promise().loopCo;

            if (!handle.done())
            {
                loopCoTerminate(&loopCo);

                while (!handle.done())
                {

                    loopRunTimeout(loopCo.loop, 3000);
                }
            }

            loopCoClose(&loopCo);
        }
    }

    TempCoroutine(const TempCoroutine &) = delete;

    TempCoroutine &operator=(const TempCoroutine &) = delete;

    TempCoroutine(TempCoroutine &&other) noexcept : handle{ other.handle }
    {
        other.handle = nullptr;
    }

    TempCoroutine &operator=(TempCoroutine &&other) noexcept
    {
        if (this == &other)
        {
            return *this;
        }

        handle = other.handle;
        other.handle = nullptr;

        return *this;
    }

    TempCoroutine(Coroutine<T> &&other) noexcept : handle{ other.handle }
    {
        other.handle = nullptr;
    }

    TempCoroutine &operator=(Coroutine<T> &&other) noexcept
    {
        handle = other.handle;
        other.handle = nullptr;

        return *this;
    }

    bool await_ready()
    {
        return handle.done();
    }

    void await_suspend(std::coroutine_handle<> co_handle)
    {
        handle.promise().loopCo.parent_handle = co_handle;

        auto &loopCo = HandleTypeBase<void>::from_address(co_handle.address()).promise().loopCo;
        loopCo.childType = LOOP_CO_CHILD_TYPE_HANDLE;
        loopCo.childAddress = handle.address();
    }

    decltype(auto) await_resume()
    {
        auto &loopCo = handle.promise().loopCo;
        if (loopCo.terminate)
        {
            throw CoroutineInterruptException();
        }

        if constexpr (std::is_void_v<T>)
        {
            return;
        }
        else
        {
            return std::move(handle.promise().value);
        }
    }

    HandleType<T> handle;
};

#endif // __CO_COROUTINE_H__
