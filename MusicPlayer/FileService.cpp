#include "FileService.h"

void FileService::get_files_by_extension(const std::filesystem::path& directory, std::vector<std::filesystem::path>& result, const std::string& extension)
{
	// 递归遍历目录
	for (const auto& entry : std::filesystem::recursive_directory_iterator(directory)) {
		// 检查是否为常规文件且后缀匹配
		if (entry.is_regular_file() && entry.path().extension() == extension) {
			// 存储绝对路径
			result.push_back(entry.path().lexically_normal());
		}
	}
}

bool FileService::isDirectoryExists(const std::string& path)
{
	std::filesystem::path dirPath(path);
	return std::filesystem::exists(dirPath) && std::filesystem::is_directory(dirPath);
}

bool FileService::isFileExists(const std::string& path)
{
	std::filesystem::path dirPath(path);
	return std::filesystem::exists(dirPath); // && filesystem::is_directory(dirPath);
}
