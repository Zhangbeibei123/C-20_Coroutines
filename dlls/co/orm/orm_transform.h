#ifndef __ORM_TRANSFORM_H__
#define __ORM_TRANSFORM_H__

#include "orm_traits.h"

#include <stdint.h>

#include <string>
#include <vector>
#include <memory>

static char* orm_val2blob(std::vector<std::string>& val, uint32_t* len)
{
    // calc len
    *len = 0;
    uint32_t size = (uint32_t)val.size();
    *len += sizeof(size);
    for (auto& v : val)
    {
        uint32_t vSize = (uint32_t)v.size();
        *len += sizeof(vSize);
        *len += vSize;
    }
    
    char* buf = new char[*len];
    char* p = buf;

    memcpy_s(p, sizeof(size), &size, sizeof(size));
    p += sizeof(size);
    for (auto& v : val)
    {
        uint32_t vSize = (uint32_t)v.size();
        memcpy_s(p, sizeof(vSize), &vSize, sizeof(vSize));
        p += sizeof(vSize);
        memcpy_s(p, vSize, v.data(), vSize);
        p += vSize;
    }

    return buf;
}

static void orm_blob2val(char* data, uint32_t len, std::vector<std::string>& val)
{
    char* p = data;
    uint32_t size = 0;
    memcpy_s(&size, sizeof(size), p, sizeof(size));

    p += sizeof(size);
    val.resize(size);
    for (auto& v : val)
    {
        uint32_t vSize = 0;
        memcpy_s(&vSize, sizeof(vSize), p, sizeof(vSize));
        p += sizeof(vSize);

        v.resize(vSize);
        memcpy_s(v.data(), vSize, p, vSize);
        p += vSize;
    }
}

#endif // __ORM_TRANSFORM_H__
