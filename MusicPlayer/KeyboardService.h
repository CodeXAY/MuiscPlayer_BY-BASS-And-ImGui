#pragma once
#ifndef __keyboardservice__h
#define __keyboardservice__h

//#include<iostream>
#include<vector>
#include<string>
#include<functional>
#include "./imgui-glfw/Include/imgui_internal.h"

class KEYLIST
{
	using CommandHandler = std::function<void()>;
public:

	KEYLIST()
	{
		this->lastFrameState = false;
	}

	void set(ImGuiKey key)
	{
		keys.emplace_back(key);
	}
	void setTitle(std::string str)
	{
		this->title = str;
	}
	std::string getTitle()
	{
		return title;
	}
	bool check()
	{
		bool f = true;
		for (auto i : keys)
		{
			f = f && ImGui::IsKeyDown(i);
			if (f == false)
			{
				lastFrameState = false;
				return false;
			}
		}
		if (!lastFrameState)
		{
			lastFrameState = true;
			return true;
		}
		else
		{
			return false;
		}
	}
	void Do()
	{
		callbackfun();
	}

	void setCallBackFun(CommandHandler cf)
	{
		this->callbackfun = cf;
	}

private:
	std::vector<ImGuiKey>keys;
	std::string title;
	CommandHandler callbackfun;
	bool lastFrameState;

};

#endif // !__keyboardservice__h
