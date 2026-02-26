#pragma once
#ifndef __imageservice__h
#define __imageservice__h

//image string -> wstring?

#include"imgui-glfw/Include/glad/glad.h"
#include "imgui-glfw/Include/GLFW/glfw3.h" 

#include<string>




#pragma comment(lib,"opengl32.lib")
#pragma comment(lib,"glfw3.lib")




class TextureListObj
{
public:
	unsigned int GLsign;
	int width, height, channels;
	std::string path;
	void operator=(TextureListObj& t);
	TextureListObj();
	TextureListObj(const TextureListObj& t) ;
	TextureListObj(TextureListObj* t);
	TextureListObj(unsigned int sign, unsigned int width, unsigned int height, int channels,std::string& path);
	bool operator==(const TextureListObj& t) const;
	bool operator==(const std::string& t) const;
	void InitTextureObj();
	void load(std::string path);
};

namespace ImageService
{
	void Set_flip_vertically(bool val);
}
#endif // !__imageservice__h
