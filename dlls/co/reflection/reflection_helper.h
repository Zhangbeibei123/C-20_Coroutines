#ifndef __REFLECTION_HELPER_H__
#define __REFLECTION_HELPER_H__

#include <tuple>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>
#include <vector>
#include <list>
#include <string>
#include <memory>
#include <type_traits>
#include <exception>

#include "reflection_traits.h"

namespace refl::helper
{
    template <size_t N, typename V, typename T>
    struct MemberSizeHelper : std::false_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 1, std::void_t<decltype(T{ {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 2, std::void_t<decltype(T{ {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 3, std::void_t<decltype(T{ {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 4, std::void_t<decltype(T{ {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 5, std::void_t<decltype(T{ {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 6, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 7, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 8, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 9, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 10, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 11, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 12, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 13, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 14, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 15, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 16, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 17, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 18, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 19, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 20, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 21, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 22, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 23, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 24, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 25, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 26, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 27, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 28, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 29, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 30, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 31, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 32, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 33, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 34, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 35, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 36, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 37, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 38, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 39, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 40, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 41, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 42, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 43, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 44, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 45, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 46, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 47, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 48, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 49, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 50, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 51, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 52, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 53, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 54, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 55, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 56, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 57, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 58, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 59, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 60, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 61, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 62, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 63, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template <typename T>
    struct MemberSizeHelper < 64, std::void_t<decltype(T{ {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {} }) > , T > : std::true_type
    {
    };

    template<typename T, size_t Start, size_t Middle>
    struct MemberSize
    {
        static constexpr size_t GetSize()
        {
            if constexpr (Start == Middle)
            {
                return Start;
            }
            else if constexpr (MemberSizeHelper<Middle, void, T>::value)
            {
                return MemberSize<T, Middle, Middle + (Middle - Start + 1) / 2>::value;
            }
            else
            {
                return MemberSize<T, Start, Start + (Middle - Start) / 2>::value;
            }
        }

        static constexpr size_t value = GetSize();
    };

    template <typename T>
    constexpr size_t count_member()
    {
        constexpr size_t max_size = sizeof(T) < 64 ? sizeof(T) : 64;
        return MemberSize<T, 0, max_size>::value;
    }


    template<typename O, typename F>
    static inline constexpr decltype(auto) foreach_member(O &&obj, F &&func)
    {
        using type = typename std::remove_cvref_t<O>;

        constexpr auto count = count_member<type>();
        static_assert(count > 0, "empty struct is not allowed!");
        static_assert(count < 64, "struct member numbers > 64 is not allowed");

        if constexpr (count == 1) {
            auto &&[a1] = obj;
            return func(a1);
        }
        else if constexpr (count == 2) {
            auto &&[a1, a2] = obj;
            return func(a1, a2);
        }
        else if constexpr (count == 3) {
            auto &&[a1, a2, a3] = obj;
            return func(a1, a2, a3);
        }
        else if constexpr (count == 4) {
            auto &&[a1, a2, a3, a4] = obj;
            return func(a1, a2, a3, a4);
        }
        else if constexpr (count == 5) {
            auto &&[a1, a2, a3, a4, a5] = obj;
            return func(a1, a2, a3, a4, a5);
        }
        else if constexpr (count == 6) {
            auto &&[a1, a2, a3, a4, a5, a6] = obj;
            return func(a1, a2, a3, a4, a5, a6);
        }
        else if constexpr (count == 7) {
            auto &&[a1, a2, a3, a4, a5, a6, a7] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7);
        }
        else if constexpr (count == 8) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8);
        }
        else if constexpr (count == 9) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9);
        }
        else if constexpr (count == 10) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
        }
        else if constexpr (count == 11) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
        }
        else if constexpr (count == 12) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12);
        }
        else if constexpr (count == 13) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13);
        }
        else if constexpr (count == 14) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14] =
                obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14);
        }
        else if constexpr (count == 15) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14,
                a15] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15);
        }
        else if constexpr (count == 16) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16);
        }
        else if constexpr (count == 17) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17);
        }
        else if constexpr (count == 18) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18);
        }
        else if constexpr (count == 19) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19);
        }
        else if constexpr (count == 20) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20);
        }
        else if constexpr (count == 21) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21);
        }
        else if constexpr (count == 22) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22);
        }
        else if constexpr (count == 23) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23);
        }
        else if constexpr (count == 24) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24);
        }
        else if constexpr (count == 25) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24,
                a25);
        }
        else if constexpr (count == 26) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26);
        }
        else if constexpr (count == 27) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27] =
                obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27);
        }
        else if constexpr (count == 28) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28] =
                obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28);
        }
        else if constexpr (count == 29) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29);
        }
        else if constexpr (count == 30) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30);
        }
        else if constexpr (count == 31) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31);
        }
        else if constexpr (count == 32) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32);
        }
        else if constexpr (count == 33) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33);
        }
        else if constexpr (count == 34) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34);
        }
        else if constexpr (count == 35) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35);
        }
        else if constexpr (count == 36) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36);
        }
        else if constexpr (count == 37) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36,
                a37);
        }
        else if constexpr (count == 38) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38);
        }
        else if constexpr (count == 39) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39);
        }
        else if constexpr (count == 40) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40] =
                obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40);
        }
        else if constexpr (count == 41) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41] =
                obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41);
        }
        else if constexpr (count == 42) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42);
        }
        else if constexpr (count == 43) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43);
        }
        else if constexpr (count == 44) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44);
        }
        else if constexpr (count == 45) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45);
        }
        else if constexpr (count == 46) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46);
        }
        else if constexpr (count == 47) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47);
        }
        else if constexpr (count == 48) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48);
        }
        else if constexpr (count == 49) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48,
                a49);
        }
        else if constexpr (count == 50) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49, a50] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49,
                a50);
        }
        else if constexpr (count == 51) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49, a50, a51] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49,
                a50, a51);
        }
        else if constexpr (count == 52) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49,
                a50, a51, a52);
        }
        else if constexpr (count == 53) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53] =
                obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49,
                a50, a51, a52, a53);
        }
        else if constexpr (count == 54) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54] =
                obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49,
                a50, a51, a52, a53, a54);
        }
        else if constexpr (count == 55) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54,
                a55] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49,
                a50, a51, a52, a53, a54, a55);
        }
        else if constexpr (count == 56) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54,
                a55, a56] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49,
                a50, a51, a52, a53, a54, a55, a56);
        }
        else if constexpr (count == 57) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54,
                a55, a56, a57] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49,
                a50, a51, a52, a53, a54, a55, a56, a57);
        }
        else if constexpr (count == 58) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54,
                a55, a56, a57, a58] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49,
                a50, a51, a52, a53, a54, a55, a56, a57, a58);
        }
        else if constexpr (count == 59) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54,
                a55, a56, a57, a58, a59] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49,
                a50, a51, a52, a53, a54, a55, a56, a57, a58, a59);
        }
        else if constexpr (count == 60) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54,
                a55, a56, a57, a58, a59, a60] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49,
                a50, a51, a52, a53, a54, a55, a56, a57, a58, a59, a60);
        }
        else if constexpr (count == 61) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54,
                a55, a56, a57, a58, a59, a60, a61] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49,
                a50, a51, a52, a53, a54, a55, a56, a57, a58, a59, a60,
                a61);
        }
        else if constexpr (count == 62) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54,
                a55, a56, a57, a58, a59, a60, a61, a62] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49,
                a50, a51, a52, a53, a54, a55, a56, a57, a58, a59, a60, a61,
                a62);
        }
        else if constexpr (count == 63) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54,
                a55, a56, a57, a58, a59, a60, a61, a62, a63] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49,
                a50, a51, a52, a53, a54, a55, a56, a57, a58, a59, a60, a61,
                a62, a63);
        }
        else if constexpr (count == 64) {
            auto &&[a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15,
                a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28,
                a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41,
                a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54,
                a55, a56, a57, a58, a59, a60, a61, a62, a63, a64] = obj;
            return func(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49,
                a50, a51, a52, a53, a54, a55, a56, a57, a58, a59, a60, a61,
                a62, a63, a64);
        }
    }
};

#endif // __REFLECTION_HELPER_H__
