#ifndef __FILE_UTILS_H__
#define __FILE_UTILS_H__

#include <string>
#include <vector>

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

class UTILS_API_EXPORT FileUtils
{
public:
    enum class Status
    {
        OK = 0,
        NotExists = 1,
        OpenFailed = 2,
        ReadFailed = 3,
        NotInitialized = 4,
        TooLarge = 5,
        ObtainSizeFailed = 6,
        NotRegularFileType = 7
    };
    struct stFileInfo
	{
		size_t fileSize;
		time_t createTime;
		time_t modifyTime;
		time_t visitTime;

        stFileInfo()
        {
            memset(this, 0, sizeof(stFileInfo));
        }
    };
    static std::vector<std::string> getAllSubDirPaths(const std::string &dirPath);

    static std::vector<std::string> getAllSubDirNames(const std::string &dirPath);

    static std::vector<std::string> getAllFilePaths(const std::string &dirPath, const std::string &suffix);

    static std::vector<std::string> getAllFileNames(const std::string &dirPath, const std::string &suffix);

    static std::vector<std::string> getAllFilePathsRecurse(const std::string &dirPath, const std::string &suffix);

    static bool createDirs(std::string path);

    static bool exist(const std::string &path);

    static bool exist_s(const std::string& path);

    static bool IsFile(std::string filepath);
    static bool isDirectoryExist(const std::string& dirPath);

    static stFileInfo getFileInfo(const std::string& filepath);
    static std::string getFileExtension(const std::string& filePath);
    static Status getContents(const std::string& filename, std::string& content);
    static void listFiles(const std::string& dirPath, std::vector<std::string>& vcFiles, const std::string& fileType = "\\*",
        const std::string& suffix = "");

    static std::string getFileName(const std::string& filePath);
    static bool writeStringToFile(const std::string& dataStr, const std::string& fullPath);
    static bool createDirectory(const std::string& dirPath);
    static std::string getFilePath(const std::string& fileFullPath);

};

#endif // __FILE_UTILS_H__
