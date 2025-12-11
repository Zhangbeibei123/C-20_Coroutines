#ifndef __DEFER_H__
#define __DEFER_H__

#include <functional>

class Defer
{
public:
    Defer(std::function<void()> &&func) : m_func(std::move(func))
    {
    }

    ~Defer()
    {
        m_func();
    }

private:
    std::function<void()> m_func;
};

#define defer_cat(x, y) defer_cat_helper(x, y)
#define defer_cat_helper(x, y) x##y
#define defer(code) Defer defer_cat(_defer_, __LINE__)([&]() { code })

#endif // __DEFER_H__
