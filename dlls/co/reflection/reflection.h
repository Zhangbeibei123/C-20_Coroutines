#ifndef __REFLECTION_H__
#define __REFLECTION_H__

#include "reflection_helper.h"
#include "reflection_serialize.h"
#include "reflection_hash.h"

namespace refl
{
    template<typename...Args>
    static inline constexpr uint32_t calculate(const Args&... args)
    {
        if constexpr (sizeof...(args) == 0)
        {
            return 0;
        }
        else
        {
            return serializable::calculate_many(args...);
        }
    }

    template<typename...Args>
    static inline constexpr uint32_t serialize(char *buff, const Args&... args)
    {
        if constexpr (sizeof...(args) == 0)
        {
            return 0;
        }
        else
        {
            return serializable::serialize_many(buff, args...);
        }
    }

    template<typename...Args>
    static inline constexpr uint32_t deserialize(const char *buff, Args&... args)
    {
        if constexpr (sizeof...(args) == 0)
        {
            return 0;
        }
        else
        {
            return serializable::deserialize_many(buff, args...);
        }
    }

    namespace persistence
    {
        struct Error
        {
            int32_t errCode;
            std::string errMsg;
        };

        template <typename T>
        static inline constexpr uint32_t cal(const T &val)
        {
            return sizeof(uint32_t) + calculate(val);
        }

        template <typename T>
        static inline constexpr Error save(char *buff, const T &val)
        {
            constexpr auto hash = hash::hash_many<T>();

            auto len = serialize(buff, hash, val);

            return {0, {}};
        }

        template <typename T>
        static inline constexpr Error load(const char *buff, T &val)
        {
            constexpr uint32_t hash = hash::hash_many<T>();

            try
            {
                uint32_t hh = 0;
                buff += deserialize(buff, hh);
                if (hash != hh)
                {
                    return {1, "data version error!"};
                }

                auto len = deserialize(buff, val);
                if (len == 0)
                {
                    return {2, "no data!"};
                }
            }
            catch (const std::exception &e)
            {
                return {3, e.what()};
            }

            return {0, {}};
        }
    }
};

#endif // __REFLECTION_H__
