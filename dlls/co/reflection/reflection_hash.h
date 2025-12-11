#ifndef REFLECTION_HASH_H
#define REFLECTION_HASH_H

#include "reflection_traits.h"
#include "reflection_helper.h"
#include <iostream>

namespace refl::hash
{
    using namespace refl::traits;
    using namespace refl::helper;

    constexpr uint32_t TRIVAL_OFFSET = 0x0000;
    constexpr uint32_t STRING_OFFSET = 0x1000;
    constexpr uint32_t VECTOR_OFFSET = 0x2000;
    constexpr uint32_t PAIR_OFFSET = 0x3000;
    constexpr uint32_t SET_OFFSET = 0x4000;
    constexpr uint32_t MAP_OFFSET = 0x5000;
    constexpr uint32_t POINTER_OFFSET = 0x6000;
    constexpr uint32_t CLASS_OFFSET = 0x7000;
    constexpr uint32_t ARRAY_OFFSET = 0x8000;
    constexpr uint32_t REPEAT_OFFSET = 0x9000;

    template <typename Arg, typename... ParentArgs, std::size_t... I>
    static inline constexpr std::size_t check_circle_impl(std::index_sequence<I...>) {
        using types_tuple = std::tuple<ParentArgs...>;
        return (std::max)(
            { (std::is_same_v<std::tuple_element_t<I, types_tuple>, Arg> ? I + 1
                                                                        : 0)... });
    }

    template <typename Arg, typename... ParentArgs>
    static inline constexpr std::size_t check_circle() {
        if constexpr (sizeof...(ParentArgs) != 0) {
            return check_circle_impl<Arg, ParentArgs...>(
                std::make_index_sequence<sizeof...(ParentArgs)>());
        }
        else {
            return 0;
        }
    }

    template <typename Arg, typename Tuple, size_t...I>
    static inline constexpr std::size_t check_circle_tuple(std::index_sequence<I...>)
    {
        return check_circle<Arg, std::tuple_element_t<I, Tuple>...>();
    }

    template <typename T>
    static inline constexpr auto hash_types()
    {
        using type = typename std::remove_cvref_t<T>;
        static_assert(std::is_class_v<type>);
        return foreach_member(declval<type>(), [](auto &&...args) constexpr
            { return declval<std::tuple<std::remove_cvref_t<decltype(args)>...>>(); });
    }

    template <typename ParentTuple, typename T, typename... Args, size_t...I>
    static inline constexpr uint32_t hash_many_cycle(std::index_sequence<I...>);

    template <typename ParentTuple, typename Tuple, size_t... I>
    static inline constexpr uint32_t hash_many_tuple(std::index_sequence<I...>)
    {
        return hash_many_cycle<ParentTuple, std::tuple_element_t<I, Tuple>...>(std::make_index_sequence<std::tuple_size_v<ParentTuple>>{});
    }

    template <typename T, typename...Args>
    static inline constexpr uint32_t hash_one_impl(uint32_t index)
    {
        using type = typename std::remove_cvref_t<T>;

        uint32_t hash = 0;
        if constexpr (std::is_trivial_v<type>)
        {
            hash += index * TRIVAL_OFFSET + (uint32_t)sizeof(type);
        }
        else if constexpr (is_c_array_v<type>)
        {
            hash += index * ARRAY_OFFSET + c_array_size<type> + hash_one_impl<std::remove_all_extents_t<type>, Args...>(1);
        }
        else if constexpr (std::is_same_v<std::string, type>)
        {
            hash += index * STRING_OFFSET;
        }
        else if constexpr (is_vector_v<type> || is_list_v<type>)
        {
            using value_type = typename type::value_type;
            hash += index * VECTOR_OFFSET + hash_one_impl<value_type, Args...>(1);
        }
        else if constexpr (is_pair_v<type>)
        {
            using first_type = typename type::first_type;
            using second_type = typename type::second_type;
            hash += index * PAIR_OFFSET + (hash_one_impl<first_type, Args...>(1) + hash_one_impl<second_type, Args...>(2));
        }
        else if constexpr (is_set_v<type> || is_unordered_set_v<type>)
        {
            using value_type = typename type::value_type;
            hash += index * SET_OFFSET + hash_one_impl<value_type, Args...>(1);
        }
        else if constexpr (is_map_v<type> || is_unordered_map_v<type>)
        {
            using key_type = typename type::key_type;
            using value_type = typename type::value_type;
            hash += index * MAP_OFFSET + (hash_one_impl<value_type, Args...>(1) + hash_one_impl<value_type, Args...>(2));
        }
        else if constexpr (is_shared_ptr_v<type> || is_unique_ptr_v<type>)
        {
            using element_type = typename type::element_type;
            hash += index * POINTER_OFFSET + hash_one_impl<element_type, Args...>(1);
        }
        else if constexpr (std::is_class_v<type>)
        {
            if constexpr (check_circle<type, Args...>() > 0)
            {
                hash = index * REPEAT_OFFSET;
            }
            else
            {
                using tuple = typename std::remove_cvref_t<decltype(hash_types<type>())>;
                hash = index * CLASS_OFFSET + hash_many_tuple<std::tuple<type, Args...>, tuple>(std::make_index_sequence<std::tuple_size_v<tuple>>{});
            }
        }
        else
        {
            static_assert(sizeof(type) == 0, "the type is not supported yet");
        }

        return hash;
    }

    template <typename ParentTuple, typename T, typename... Args, size_t...I>
    static inline constexpr uint32_t hash_many_cycle(std::index_sequence<I...>)
    {
        constexpr uint32_t size = sizeof...(Args);
        constexpr uint32_t index = size + 1;
        if constexpr (size > 0)
        {
            return hash_one_impl<T, std::tuple_element_t<I, ParentTuple>...>(index) + hash_many_cycle<ParentTuple, Args...>(std::make_index_sequence<std::tuple_size_v<ParentTuple>>{});
        }
        else
        {
            return hash_one_impl<T, std::tuple_element_t<I, ParentTuple>...>(index);
        }
    }

    template <typename T, typename... Args>
    static inline constexpr uint32_t hash_many()
    {
        constexpr uint32_t size = sizeof...(Args);
        constexpr uint32_t index = size + 1;
        if constexpr (size > 0)
        {
            return hash_one_impl<T>(index) + hash_many<Args...>();
        }
        else
        {
            return hash_one_impl<T>(index);
        }
    }
};

#endif // REFLECTION_HASH_H
