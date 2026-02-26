#pragma once
#ifndef __musiclist__h
#define __musiclist__h

#include"AudioService.h"
#include"ImageService.h"
#include"FileService.h"
#include"MessageService.h"
#define INFOFILE "MusicPlayer.list"
#define AUTOGRAPH "./source/Auto.jpg"
#define PLAYERINFO "PlayerInfo.ini"
#define ENDL "\n"
#include<memory>
#include "imgui-glfw/Include/imgui.h"

class FileTree_File
{
public:
	std::string name;
	int index;
	explicit FileTree_File(const std::string& fileName, const int ind) : name(fileName), index(ind) {};
};

class FileTree_Dictory
{
public:
	std::string name;
	std::vector<FileTree_File*>children;
	explicit FileTree_Dictory(const std::string& fileName) : name(fileName) {};
};

class FileTreeBASS
{
public:
	std::vector<FileTree_Dictory*>children;
	std::string name;
};

class C32
{
public:
	char data[32];
	void operator=(const char* str)
	{
		ZeroMemory(data, sizeof(data));
		strcpy_s(this->data, str);
	}
	void operator=(const C32 c)
	{
		ZeroMemory(data, sizeof(data));
		strcpy_s(this->data, c.data);
	}

	bool operator==(const C32 c)
	{
		return strcmp(data, c.data);
	}

	bool operator==(const std::string c)
	{
		return strcmp(data, c.c_str());
	}

	bool operator==(const char* c)
	{
		return strcmp(data, c);
	}

	C32() { ZeroMemory(data, sizeof(data)); }
	C32(std::string str) {
		ZeroMemory(data, sizeof(data));
		strcpy_s(this->data, str.c_str());
	}
	C32(char t[32])
	{
		ZeroMemory(data, sizeof(data));
		strcpy_s(data, t);
	}
};

class ColorObj
{
public:
	std::string name;
	ImGuiCol_ type;
	ImVec4 color;
	ImVec4 bac;

	ColorObj(std::string s, ImGuiCol_ t, ImVec4 c) :name(s), type(t), color(c), bac(c) {};
	ColorObj() {};
	void BackUp()
	{
		color = bac;
	}

	void Update()
	{
		bac = color;
	}

	float* get()
	{
		return (float*)&color;
	}

	void operator=(const ColorObj &t)
	{
		this->color = t.color;
		this->bac = t.bac;
		this->name = t.name;
	}

	void operator=(const  ImVec4 &t)
	{
		this->color = t;
		this->bac = t;
	}
};

class PlayerInfo
{
public:
	int mainStyle;
	int value;// = 30;
	float radius;;// = 0.5f;
	float scale;// = 1.5f;
	float volume;// = 0.5;
	ImVec4 ClearColor;
	std::vector<ColorObj>mColors;
	std::fstream stream;
	bool IsOpenConsole;

	void LoadFromDisk();
	void SaveIntoDisk();


};



class MusicPlayList
{
public:
	FileTreeBASS root;
	std::wstring UTF8ToWide(const std::string& utf8);
	HSTREAM data;
	HFX reverbFX;
	std::vector<HstreamListObj>list;
	std::vector<TextureListObj>texlist;
	std::vector<std::string>datapath;
	
	std::vector<C32>InfoData;
	std::vector<C32>InfoBack;

	void CPBackToData()
	{
		InfoData.clear();
		for (auto i : InfoBack)
		{
			InfoData.emplace_back(i);
		}
	}

	void CPDataToBack()
	{
		InfoBack.clear();
		for (auto i : InfoData)
		{
			InfoBack.emplace_back(i);
		}
	}

	void Init(std::string);
	void Reload();
	void Release();
	void ReleaseFileTree()
	{
		for (auto i : root.children)
		{
			for (auto j : i->children)
			{
				delete j;
			}
			delete i;
		}
	}

private:
	void LoadList();

	//void LoadList();
	//void LoadListE();
};

#endif // !__musiclist__h
