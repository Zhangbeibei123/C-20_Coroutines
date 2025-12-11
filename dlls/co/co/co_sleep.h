#ifndef __CO_SLEEP_H__
#define __CO_SLEEP_H__

#include "../loop/loop.h"
#include "co_coroutine.h"

// co_await co_sleep(50);
static inline auto co_sleep(int32_t ms)
{
    struct Awaitable
    {
        int32_t ms;
        LoopTimer timer;
        std::coroutine_handle<> handle;

        Awaitable(int32_t ms) : ms{ ms }
        {
            assert(isLoopThread());
            loopTimerInit(&timer, threadLoop());
        }

        ~Awaitable()
        {
            loopTimerClose(&timer);
        }

        bool await_ready()
        {
            if (ms <= 0)
            {
                return true;
            }

            return false;
        }

        bool await_suspend(std::coroutine_handle<> co_handle)
        {
            handle = co_handle;
            auto &loopCo = HandleTypeBase<void>::from_address(co_handle.address()).promise().loopCo;
            loopCo.childType = LOOP_CO_CHILD_TYPE_TIMER;
            loopCo.childAddress = &timer;

            loopTimerStart(&timer, (uint64_t)ms * 1000, callback);

            return true;

            // resume
        }

        void await_resume()
        {
            if (handle)
            {
                auto &loopCo = HandleTypeBase<void>::from_address(handle.address()).promise().loopCo;
                loopCo.childType = LOOP_CO_CHILD_TYPE_UNKNOWN;
                loopCo.childAddress = nullptr;

                if (loopCo.terminate)
                {
                    throw CoroutineInterruptException();
                }
            }
        }

        static void callback(LoopTimer *timer, int error)
        {
            Awaitable *wait = MEMBER_TO_TYPE(timer, Awaitable, timer);
            wait->handle.resume();
        }
    };

    return Awaitable{ ms };
}

static inline Coroutine<void> coro_sleep(int32_t ms)
{
    co_await co_sleep(ms);
}

#endif // __CO_SLEEP_H__
