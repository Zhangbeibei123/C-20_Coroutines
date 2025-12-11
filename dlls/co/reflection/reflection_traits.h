#ifndef __REFLECTION_TRAITS_H__
#define __REFLECTION_TRAITS_H__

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

#if !__has_include(<concepts>)
namespace std {

    template <typename _Ty>
    using remove_cvref_t = typename remove_cv_t<typename remove_reference_t<_Ty>>;

    template <class>
    inline constexpr bool is_bounded_array_v = false;

    template <class _Ty, size_t _Nx>
    inline constexpr bool is_bounded_array_v<_Ty[_Nx]> = true;

    template <class _Ty>
    struct is_bounded_array : bool_constant<is_bounded_array_v<_Ty>> {};

    template <class>
    inline constexpr bool is_unbounded_array_v = false;

    template <class _Ty>
    inline constexpr bool is_unbounded_array_v<_Ty[]> = true;

    template <class _Ty>
    struct is_unbounded_array : bool_constant<is_unbounded_array_v<_Ty>> {};
};
#endif

namespace refl::traits
{
    template <class T>
    constexpr bool is_c_array_v = std::is_array_v<T> && (std::extent_v<std::remove_cvref_t<T>> > 0);

    template <class T>
    struct is_vector : public std::false_type {};

    template <class T>
    struct is_vector<std::vector<T>> : public std::true_type {};

    template<class T>
    constexpr bool is_vector_v = is_vector<T>::value;

    template <class T>
    struct is_list : public std::false_type {};

    template <class T>
    struct is_list<std::list<T>> : public std::true_type {};

    template<class T>
    constexpr bool is_list_v = is_list<T>::value;

    template <class T>
    struct is_pair : public std::false_type {};

    template <class Key, class Value>
    struct is_pair<std::pair<Key, Value>> : public std::true_type {};

    template<class T>
    constexpr bool is_pair_v = is_pair<T>::value;

    template <class T>
    struct is_set : public std::false_type {};

    template <class T>
    struct is_set<std::set<T>> : public std::true_type {};

    template<class T>
    constexpr bool is_set_v = is_set<T>::value;

    template <class T>
    struct is_unordered_set : public std::false_type {};

    template <class T>
    struct is_unordered_set<std::unordered_set<T>> : public std::true_type {};

    template<class T>
    constexpr bool is_unordered_set_v = is_unordered_set<T>::value;

    template <class T>
    struct is_map : public std::false_type {};

    template <class Key, class Value>
    struct is_map<std::map<Key, Value>> : public std::true_type {};

    template<class T>
    constexpr bool is_map_v = is_map<T>::value;

    template <class T>
    struct is_unordered_map : public std::false_type {};

    template <class Key, class Value>
    struct is_unordered_map<std::unordered_map<Key, Value>> : public std::true_type {};

    template<class T>
    constexpr bool is_unordered_map_v = is_unordered_map<T>::value;

    template <class T>
    struct is_shared_ptr : public std::false_type {};

    template <class T>
    struct is_shared_ptr<std::shared_ptr<T>> : public std::true_type {};

    template<class T>
    constexpr bool is_shared_ptr_v = is_shared_ptr<T>::value;

    template <class T>
    struct is_weak_ptr : public std::false_type {};

    template <class T>
    struct is_weak_ptr<std::weak_ptr<T>> : public std::true_type {};

    template<class T>
    constexpr bool is_weak_ptr_v = is_weak_ptr<T>::value;

    template <class T>
    struct is_unique_ptr : public std::false_type {};

    template <class T>
    struct is_unique_ptr<std::unique_ptr<T>> : public std::true_type {};

    template <class T>
    constexpr bool is_unique_ptr_v = is_unique_ptr<T>::value;

    template <class _Ty>
    constexpr bool is_signed_integral_v = std::_Is_any_of_v<std::remove_cv_t<_Ty>, char, signed char,
        wchar_t,
#ifdef __cpp_char8_t
        char8_t,
#endif // __cpp_char8_t
        char16_t, char32_t, short, int, long, long long>;

    template <class _Ty>
    constexpr bool is_unsigned_integral_v = std::_Is_any_of_v<std::remove_cv_t<_Ty>, unsigned char, unsigned short, unsigned int, unsigned long, unsigned long long>;

    template<class T>
    constexpr bool is_trivially_class_v = std::is_trivially_constructible_v<T> && std::is_trivially_destructible_v<T> && !std::is_arithmetic_v<T>;


    template <class T>
    constexpr auto c_array_size = std::extent_v<std::remove_cvref_t<T>>;

    [[noreturn]] inline void unreachable() {
        // Uses compiler specific extensions if possible.
        // Even if no extension is used, undefined behavior is still raised by
        // an empty function body and the noreturn attribute.
#ifdef __GNUC__  // GCC, Clang, ICC
        __builtin_unreachable();
#elif defined(_MSC_VER)  // msvc
        __assume(false);
#endif
    }

    template <typename T>
    [[noreturn]] constexpr T declval() {
        unreachable();
    }
};

#endif // __REFLECTION_TRAITS_H__
