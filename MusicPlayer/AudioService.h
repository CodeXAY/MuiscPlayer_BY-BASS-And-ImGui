#pragma once
#ifndef __audioservice_h
#define __audioservice_h

#include<Windows.h>
#include"./bass/bass.h"
#include"./bassfx/bass_fx.h"

#include<string>
#include<iostream>
#include<fstream>
#include<vector>
#include<io.h>
#include<filesystem>

#pragma comment(lib,"./bass/bass.lib")
#pragma comment(lib,"./bassfx/bass_fx.lib")

class HstreamListObj
{
public:
	/*HSTREAM data;*/
	std::string path;
	QWORD length;
	float originalFreq;
	/*HFX reverbFX;*/
	void operator=(HstreamListObj& t);

	HstreamListObj();



	HstreamListObj(QWORD length,
		float originalFreq,
		HFX reverbFX);

	bool operator==(const HstreamListObj& t) const;

	bool operator==(const std::string& t) const;
	void Release();
};

namespace BassAudio
{

	bool Initialize();
	HSTREAM LoadMusic(std::wstring path);
	void PlayChannel(HSTREAM target);
	void Pause(HSTREAM target);
	void SetPitch(HSTREAM target, float rate);//rate from 0.5f to 2.0f;
	void Release();
	void SetVolume(HSTREAM target, float Vol);//from -0.0f to 1.0f
	HFX SetFX(HSTREAM target, DWORD type);
	void ResetChannelEffects(DWORD channel);
};

#endif // !__audioservice_h
