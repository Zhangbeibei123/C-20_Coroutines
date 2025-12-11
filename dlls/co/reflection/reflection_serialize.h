#ifndef __REFLECTION_SERIALIZE_H__
#define __REFLECTION_SERIALIZE_H__

#include "reflection_traits.h"
#include "reflection_helper.h"
#include <iostream>

namespace refl::serializable
{
    using namespace refl::traits;
    using namespace refl::helper;

    constexpr uint32_t SERIALIZE_SIZE_FLAG = 0xABCDEF;

    struct SerializeSize
    {
        uint32_t sizeFlag : 24;
        uint32_t sizeM256 : 8;
        uint32_t size;
    };

    static inline uint32_t calculate_size(uint32_t size)
    {
        return sizeof(SerializeSize);
    }

    static inline uint32_t serialize_size(char *buf, uint32_t size)
    {
        SerializeSize serSize;
        serSize.sizeFlag = SERIALIZE_SIZE_FLAG;
        serSize.sizeM256 = size % 256;
        serSize.size = size;
        memcpy_s(buf, sizeof(SerializeSize), &serSize, sizeof(SerializeSize));

        return sizeof(SerializeSize);
    }

    static inline uint32_t deserialize_size(const char *buf, uint32_t &size)
    {
        SerializeSize serSize;
        memcpy_s(&serSize, sizeof(SerializeSize), buf, sizeof(SerializeSize));
        if (serSize.sizeFlag != SERIALIZE_SIZE_FLAG)
        {
            throw std::exception("size flag check failure!");
        }

        if ((serSize.size % 256) != serSize.sizeM256)
        {
            throw std::exception("size mode check failure!");
        }

        size = serSize.size;

        return sizeof(SerializeSize);
    }

    template <typename T, typename... Args>
    static inline constexpr uint32_t calculate_many(const T &item, const Args&...items);

    template <typename T>
    static inline constexpr uint32_t calculate_one(const T &item)
    {
        using type = typename std::remove_cvref_t<T>;

        uint32_t size = 0;

        if constexpr (std::is_trivially_copyable_v<type>)
        {
            size += (uint32_t)sizeof(type);
        }
        else if constexpr (is_c_array_v<type>)
        {
            for (auto &i : item)
            {
                size += calculate_one(i);
            }
        }
        else if constexpr (std::is_same_v<std::string, type>)
        {
            using value_type = typename type::value_type;

            size += calculate_size((uint32_t)item.size());
            size += (uint32_t)(item.size() * sizeof(value_type));
        }
        else if constexpr (is_vector_v<type> || is_list_v<type>)
        {
            using value_type = typename type::value_type;

            size += calculate_size((uint32_t)item.size());
            if constexpr (std::is_trivially_copyable_v<value_type>)
            {
                size += (uint32_t)(item.size() * sizeof(value_type));
            }
            else
            {
                for (auto &i : item)
                {
                    size += calculate_one(i);
                }
            }
        }
        else if constexpr (is_pair_v<type>)
        {
            size += calculate_one(item.first);
            size += calculate_one(item.second);
        }
        else if constexpr (is_set_v<type> || is_unordered_set_v<type>)
        {
            using value_type = typename type::value_type;

            size += calculate_size((uint32_t)item.size());
            if constexpr (std::is_trivially_copyable_v<value_type>)
            {
                size += (uint32_t)(item.size() * sizeof(value_type));
            }
            else
            {
                for (auto &i : item)
                {
                    size += calculate_one(i);
                }
            }
        }
        else if constexpr (is_map_v<type> || is_unordered_map_v<type>)
        {
            using value_type = typename type::value_type;

            size += calculate_size((uint32_t)item.size());
            for (auto &i : item)
            {
                size += calculate_one(i);
            }
        }
        else if constexpr (is_shared_ptr_v<type> || is_unique_ptr_v<type>)
        {
            size += (uint32_t)sizeof(uint8_t);
            if (item != nullptr)
            {
                size += calculate_one(*item);
            }
        }
        else if constexpr (std::is_class_v<type>)
        {
            foreach_member(item, [&](auto &&...items) constexpr {
                size += calculate_many(items...);
                });
        }
        else
        {
            static_assert(sizeof(type) == 0, "the type is not supported yet");
        }

        return size;
    }

    template <typename T, typename... Args>
    static inline constexpr uint32_t calculate_many(const T &item, const Args&...items)
    {
        if constexpr (sizeof...(items) > 0)
        {
            return calculate_one(item) + calculate_many(items...);
        }
        else
        {
            return calculate_one(item);
        }
    }

    template <typename T, typename... Args>
    static inline constexpr uint32_t serialize_many(char *buff, const T &item, const Args&... items);

    template <typename T>
    static inline constexpr uint32_t serialize_one(char *buf, const T &item)
    {
        using type = typename std::remove_cvref_t<T>;

        uint32_t size = 0;
        if constexpr (std::is_trivially_copyable_v<type>)
        {
            memcpy_s(buf + size, sizeof(type), &item, sizeof(type));
            size += (uint32_t)sizeof(type);
        }
        else if constexpr (is_c_array_v<type>)
        {
            for (auto &i : item)
            {
                size += serialize_one(buf + size, i);
            }
        }
        else if constexpr (std::is_same_v<std::string, type>)
        {
            using value_type = typename type::value_type;

            size += serialize_size(buf + size, (uint32_t)item.size());

            const uint32_t contentSize = (uint32_t)(item.size() * sizeof(value_type));
            if (contentSize > 0)
            {
                memcpy_s(buf + size, contentSize, item.data(), contentSize);
                size += contentSize;
            }
        }
        else if constexpr (is_vector_v<type>)
        {
            using value_type = typename type::value_type;

            size += serialize_size(buf + size, (uint32_t)item.size());

            if constexpr (std::is_trivially_copyable_v<value_type>)
            {
                const uint32_t contentSize = (uint32_t)(item.size() * sizeof(value_type));
                if (contentSize > 0)
                {
                    memcpy_s(buf + size, contentSize, item.data(), contentSize);
                    size += contentSize;
                }
            }
            else
            {
                for (auto &i : item)
                {
                    size += serialize_one(buf + size, i);
                }
            }
        }
        else if constexpr (is_list_v<type>)
        {
            using value_type = typename type::value_type;

            size += serialize_size(buf + size, (uint32_t)item.size());
            for (auto &i : item)
            {
                size += serialize_one(buf + size, i);
            }
        }
        else if constexpr (is_pair_v<type>)
        {
            size += serialize_one(buf + size, item.first);
            size += serialize_one(buf + size, item.second);
        }
        else if constexpr (is_set_v<type> || is_unordered_set_v<type>)
        {
            using value_type = typename type::value_type;

            size += serialize_size(buf + size, (uint32_t)item.size());

            for (auto &i : item)
            {
                size += serialize_one(buf + size, i);
            }
        }
        else if constexpr (is_map_v<type> || is_unordered_map_v<type>)
        {
            using value_type = typename type::value_type;

            size += serialize_size(buf + size, (uint32_t)item.size());

            for (auto &i : item)
            {
                size += serialize_one(buf + size, i);
            }
        }
        else if constexpr (is_shared_ptr_v<type> || is_unique_ptr_v<type>)
        {
            const uint8_t exist = item == nullptr ? 0 : 1;
            memcpy_s(buf + size, sizeof(exist), &exist, sizeof(exist));
            size += (uint32_t)sizeof(exist);

            if (exist)
            {
                size += serialize_one(buf + size, *item);
            }
        }
        else if constexpr (std::is_class_v<type>)
        {
            foreach_member(item, [&](auto &&...items) constexpr {
                size += serialize_many(buf + size, items...);
                });
        }
        else
        {
            static_assert(sizeof(type) == 0, "the type is not supported yet");
        }

        return size;
    }

    template <typename T, typename... Args>
    static inline constexpr uint32_t serialize_many(char *buff, const T &item, const Args&... items)
    {
        if constexpr (sizeof...(items) > 0)
        {
            const auto size = serialize_one(buff, item);
            return size + serialize_many(buff + size, items...);
        }
        else
        {
            return serialize_one(buff, item);
        }
    }

    template <typename T, typename... Args>
    static inline constexpr uint32_t deserialize_many(const char *buff, T &item, Args&... items);

    template <typename T>
    static inline constexpr uint32_t deserialize_one(const char *buf, T &item)
    {
        using type = typename std::remove_cvref_t<T>;

        uint32_t size = 0;
        if constexpr (std::is_trivially_copyable_v<type>)
        {
            memcpy_s(&item, sizeof(type), buf + size, sizeof(type));
            size += (uint32_t)sizeof(type);
        }
        else if constexpr (is_c_array_v<type>)
        {
            for (auto &i : item)
            {
                size += deserialize_one(buf + size, i);
            }
        }
        else if constexpr (std::is_same_v<std::string, type>)
        {
            using value_type = typename type::value_type;

            uint32_t itemSize = 0;
            size += deserialize_size(buf + size, itemSize);

            const uint32_t contentSize = (uint32_t)(itemSize * sizeof(value_type));
            if (contentSize > 0)
            {
                item.resize(itemSize);
                memcpy_s(item.data(), contentSize, buf + size, contentSize);
                size += contentSize;
            }
        }
        else if constexpr (is_vector_v<type>)
        {
            using value_type = typename type::value_type;

            uint32_t itemSize = 0;
            size += deserialize_size(buf + size, itemSize);

            if constexpr (std::is_trivially_copyable_v<value_type>)
            {
                const uint32_t contentSize = (uint32_t)(itemSize * sizeof(value_type));
                if (contentSize > 0)
                {
                    item.resize(itemSize);
                    memcpy_s(item.data(), contentSize, buf + size, contentSize);
                    size += contentSize;
                }
            }
            else
            {
                item.resize(itemSize);
                for (auto &i : item)
                {
                    size += deserialize_one(buf + size, i);
                }
            }
        }
        else if constexpr (is_list_v<type>)
        {
            using value_type = typename type::value_type;

            uint32_t itemSize = 0;
            size += deserialize_size(buf + size, itemSize);

            item.resize(itemSize);
            for (auto &i : item)
            {
                size += deserialize_one(buf + size, i);
            }
        }
        else if constexpr (is_pair_v<type>)
        {
            size += deserialize_one(buf + size, item.first);
            size += deserialize_one(buf + size, item.second);
        }
        else if constexpr (is_set_v<type> || is_unordered_set_v<type>)
        {
            using value_type = typename type::value_type;

            uint32_t itemSize = 0;
            size += deserialize_size(buf + size, itemSize);

            for (uint32_t i = 0; i < itemSize; i++)
            {
                value_type val;
                size += deserialize_one(buf + size, val);
                item.emplace(val);
            }
        }
        else if constexpr (is_map_v<type> || is_unordered_map_v<type>)
        {
            using key_type = typename type::key_type;
            using mapped_type = typename type::mapped_type;

            uint32_t itemSize = 0;
            size += deserialize_size(buf + size, itemSize);

            for (uint32_t i = 0; i < itemSize; i++)
            {
                std::pair<key_type, mapped_type> val;
                size += deserialize_one(buf + size, val);
                item.emplace(val);
            }
        }
        else if constexpr (is_shared_ptr_v<type> || is_unique_ptr_v<type>)
        {
            using element_type = typename type::element_type;
            uint8_t exist = 0;
            memcpy_s(&exist, sizeof(exist), buf + size, sizeof(exist));
            size += (uint32_t)sizeof(exist);

            if (exist)
            {
                item = std::make_shared<element_type>();
                size += deserialize_one(buf + size, *item);
            }
        }
        else if constexpr (std::is_class_v<type>)
        {
            foreach_member(item, [&](auto &&...items) constexpr {
                size += deserialize_many(buf + size, items...);
                });
        }
        else
        {
            static_assert(sizeof(type) == 0, "the type is not supported yet");
        }

        return size;
    }

    template <typename T, typename... Args>
    static inline constexpr uint32_t deserialize_many(const char *buff, T &item, Args&... items)
    {
        if constexpr (sizeof...(items) > 0)
        {
            const auto size = deserialize_one(buff, item);
            return size + deserialize_many(buff + size, items...);
        }
        else
        {
            return deserialize_one(buff, item);
        }
    }
};

#endif // __REFLECTION_SERIALIZE_H__
