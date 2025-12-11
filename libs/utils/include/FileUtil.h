#pragma once
#include <string>
#include <vector>

#include "macro.h"

#ifdef _UTILS_API_EXPORT
#define UTILS_API_EXPORT API_EXPORT
#else
#define UTILS_API_EXPORT
#endif

class UTILS_API_EXPORT FileUtil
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

public:
	FileUtil() = delete;

	static std::string getExePath();
	static bool createDirectory(const std::string& dirPath);
	static bool removeDirectory(const std::string& dirPath);
	static bool isFileExist(const std::string& filename);
	static bool createFile(const std::string& filePath);
	static std::string getFileExtension(const std::string& filePath);
	static std::string getFileName(const std::string& filePath);
	static std::string getFilePath(const std::string& fileFullPath);
	static std::string replaceWin32Path(const std::string& filePath);
	static bool isDirectoryExist(const std::string& dirPath);
	static bool removeFile(const std::string &filepath);
	static bool renameFile(const std::string &path, const std::string &oldname, const std::string &name);
	static long getFileSize(const std::string &filepath);
	static time_t getFileModifyTime(const std::string& filepath);
	static stFileInfo getFileInfo(const std::string& filepath);
	static void getCurrentDir(const std::string& dirPath, std::vector<std::string>& vcDirs);
	static void listFiles(const std::string& dirPath, std::vector<std::string>& vcFiles, const std::string& fileType = "\\*",
		const std::string& suffix = "");
	static Status getContents(const std::string& filename, std::string& content);
	static bool writeStringToFile(const std::string& dataStr, const std::string& fullPath);
	static bool copyFile(const std::string& filePath, const std::string& newFilePath);
	static bool isAbsolutePath(const std::string& path);
	static std::string getFullPath(const std::string& rootPath, const std::string& inputPath);
	static bool setFileTime(const std::string& filePath, time_t createTime, time_t modifyTime, time_t visitTime);
};

