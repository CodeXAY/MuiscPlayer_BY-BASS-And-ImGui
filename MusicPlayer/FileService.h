#pragma once
#ifndef __fileservice__h
#define __fileservice__h

#include<iostream>
#include<io.h>
#include<filesystem>
#include<fstream>	
#include<vector>
namespace fs = std::filesystem;
namespace FileService
{
	
	void get_files_by_extension(const std::filesystem::path & directory, std::vector<std::filesystem::path>& result, const std::string& extension);
	bool isDirectoryExists(const std::string& path);
	bool isFileExists(const std::string& path);
	

}



#endif // !
