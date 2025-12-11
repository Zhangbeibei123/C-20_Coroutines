#ifndef __ZIP_UTILS_H__
#define __ZIP_UTILS_H__

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

static constexpr int ZIP_OK = 0;
static constexpr int ZIP_ERROR = -1;
static constexpr int ZIP_BUF_ERROR = -5;

class UTILS_API_EXPORT ZipUtils
{
public:
    static unsigned long bound(unsigned long size);

    static int compress(unsigned char *dest, unsigned long *destSize, const unsigned char *src, unsigned long srcSize);

    static int uncompress(unsigned char *dest, unsigned long *destSize, const unsigned char *src, unsigned long srcSize);

    static int compressZipFile(unsigned char *dest, unsigned long *destSize, const unsigned char *src, unsigned long srcSize);

    static int uncompressZipFile(unsigned char *dest, unsigned long *destSize, const unsigned char *src, unsigned long srcSize);

    static int writeZipFiledata(const char *destPath, const unsigned char *src, unsigned long srcSize);

    static int readZipFiledata(unsigned char *dest, unsigned long destSize, const char *srcPath);
};

#endif // __ZIP_UTILS_H__
