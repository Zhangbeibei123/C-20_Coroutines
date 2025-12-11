#ifndef __CO_NOTIFY_H__
#define __CO_NOTIFY_H__

#include "../co_coroutine.h"

#include <memory>

#include <assert.h>

class CoNotify
{
public:
    struct Awaitable
    {
        DLList node;

        CoNotify *notify;
        int32_t timeout;

        LoopTimer timer;
        std::coroutine_handle<> handle;
        bool success;

        Awaitable(CoNotify *n, int32_t timeout)
            : notify{ n }, timeout{ timeout }, success{ false }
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
            if (timeout == 0)
            {
                return true;
            }

            return false;
        }

        bool await_suspend(std::coroutine_handle<> co_handle)
        {
            handle = co_handle;
            DLListHeadAdd(&notify->m_list, &node);
            
            // co_await notify.wait(50)
            if (timeout > 0)
            {
                loopTimerStart(&timer, (uint64_t)timeout * 1000, timer_callback);

                auto &loopCo = HandleTypeBase<void>::from_address(co_handle.address()).promise().loopCo;
                loopCo.childType = LOOP_CO_CHILD_TYPE_TIMER;
                loopCo.childAddress = &timer;
            }
            else
            {
                auto &loopCo = HandleTypeBase<void>::from_address(co_handle.address()).promise().loopCo;
                loopCo.childType = LOOP_CO_CHILD_TYPE_NOTIFY;
                loopCo.childAddress = notify;
            }

            return true;
        }

        bool await_resume()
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

            return success;
        }

        static void timer_callback(LoopTimer *timer, int error)
        {
            Awaitable *wait = MEMBER_TO_TYPE(timer, Awaitable, timer);
            DLListRemove(&wait->node);

            errno = ETIMEDOUT;
            wait->success = false;
            wait->handle.resume();
        }
    };

    // co_await notify.wait(-1)
    auto wait(int32_t timeout)
    {
        return Awaitable{ this, timeout };
    }

public:
    CoNotify()
    {
        assert(isLoopThread());

        DLListInit(&m_list);
        DLListInit(&m_resumeList);

        loopPostInit(&m_post, threadLoop(), callback);
    }

    ~CoNotify()
    {
        loopPostClose(&m_post);
    }

    CoNotify(const CoNotify &other) = delete;

    CoNotify &operator=(const CoNotify &other) = delete;

    void notify(bool success)
    {
        m_success = success;

        if (DL_LIST_EMPTY(&m_list))
        {
            return;
        }

        DLListTailAddList(&m_resumeList, &m_list);
        DLListRemove(&m_list);
        DLListInit(&m_list);

        loopPostSend(&m_post);
    }

    void notify(bool success, std::shared_ptr<void> data)
    {
        m_success = success;
        m_data = std::move(data);

        if (DL_LIST_EMPTY(&m_list))
        {
            return;
        }

        DLListTailAddList(&m_resumeList, &m_list);
        DLListRemove(&m_list);
        DLListInit(&m_list);

        loopPostSend(&m_post);
    }

    template <class T>
    std::shared_ptr<T> data() const
    {
        return std::static_pointer_cast<T>(m_data);
    }

private:
    static void callback(LoopPost *post)
    {
        CoNotify *self = MEMBER_TO_TYPE(post, CoNotify, m_post);
        self->resume();
    }

    void resume()
    {
        DLList list;
        DL_LIST_MOVE(&m_resumeList, &list);

        while (!DL_LIST_EMPTY(&list))
        {
            Awaitable *wait = (Awaitable *)DLListTakeFirst(&list);
            wait->success = m_success;
            wait->handle.resume();
        }
    }

private:
    LoopPost m_post;

    DLList m_list;
    DLList m_resumeList;

    bool m_success;
    std::shared_ptr<void> m_data;
};

#endif // __CO_NOTIFY_H__
