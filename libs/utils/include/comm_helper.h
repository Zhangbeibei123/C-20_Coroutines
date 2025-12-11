#pragma once
#include <type_traits>
#include <algorithm>
#include <cmath>

namespace comm_helper
{
    template <typename T> //
    auto numEq(T lhs, T rhs) -> std::enable_if_t<std::is_arithmetic_v<T>, bool>
    {
        if constexpr (std::is_floating_point<T>())
        {
            return std::fabs(lhs - rhs) < std::numeric_limits<T>::epsilon();
        }
        else
        {
            return lhs == rhs;
        }
    };
}