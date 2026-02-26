#include"ImageService.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"	


void TextureListObj::operator=(TextureListObj& t)
{
	this->GLsign = t.GLsign;
	this->width = t.width;
	this->height = t.height;
	this->channels = t.channels;
	this->path = t.path;
}
TextureListObj::TextureListObj()
{
	this->GLsign = 0;
	this->channels = 0;
	this->height = 0;
	this->width = 0;
}
TextureListObj::TextureListObj(const TextureListObj& t)
{
	this->GLsign = t.GLsign;
	this->width = t.width;
	this->height = t.height;
	this->channels = t.channels;
	this->path = t.path;
}
TextureListObj::TextureListObj(TextureListObj* t)
{
	this->GLsign = t->GLsign;
	this->width = t->width;
	this->height = t->height;
	this->channels = t->channels;
	this->path = t->path;
}

TextureListObj::TextureListObj(unsigned int sign,unsigned int width,unsigned int height,int channels,std::string& path)
{
	this->GLsign = sign;
	this->width = width;
	this->height = height;
	this->channels = channels;
	this->path = path;
}
bool TextureListObj::operator==(const TextureListObj& t) const
{

	if (path == t.path)
	{
		return true;
	}
	return false;
}
bool TextureListObj::operator==(const std::string& t) const
{

	if (path == t)
	{
		return true;
	}
	return false;
}

void TextureListObj::InitTextureObj()
{
	glGenTextures(1, &GLsign);
	glBindTexture(GL_TEXTURE_2D, GLsign);
	// set the texture wrapping parameters
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	// set texture wrapping to GL_REPEAT (default wrapping method)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	// set texture filtering parameters
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}


void TextureListObj::load(std::string path)
{
	unsigned char* data = stbi_load((path).c_str(), &width, &height, &channels, 0);
	if (data)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		//std::cout << "Failed to load texture " << std::endl;
	}
	stbi_image_free(data);
}

void ImageService::Set_flip_vertically(bool val)
{
	stbi_set_flip_vertically_on_load(val);
}
