#include"AudioService.h"

void HstreamListObj::operator=(HstreamListObj& t)
{
	this->path = t.path;
	//data = t.data;
	this->originalFreq = t.originalFreq;
	this->length = t.length;
	//this->reverbFX = t.reverbFX;
}

HstreamListObj::HstreamListObj() {}
HstreamListObj::HstreamListObj(QWORD length, float originalFreq, HFX reverbFX)
{

	{
		this->path = path;
		this->originalFreq = originalFreq;
		this->length = length;
		//this->reverbFX = reverbFX;

	}
}
bool HstreamListObj::operator==(const HstreamListObj& t) const
{

	if (path == t.path)
	{
		return 1;
	}

}

bool HstreamListObj::operator==(const std::string& t) const
{

		if (path == t)
		{
			return 1;
		}

	}

void HstreamListObj::Release()

{
	//BASS_StreamFree(data);
}

bool BassAudio::Initialize()
{
	if (!BASS_Init(-1, 44100, 0, NULL, NULL)) {
		return -1;
	}
}

HSTREAM BassAudio::LoadMusic(std::wstring path)
{
	return BASS_StreamCreateFile(FALSE, path.c_str(), 0, 0, 0);
}

void BassAudio::PlayChannel(HSTREAM target)
{
	BASS_ChannelPlay(target, false);

}

void BassAudio::Pause(HSTREAM target)
{
	BASS_ChannelPause(target);
}

void BassAudio::SetPitch(HSTREAM target, float rate)
{
	BASS_ChannelSetAttribute(target, BASS_ATTRIB_FREQ, rate);
}

void BassAudio::Release()
{
	BASS_Free();
}

void BassAudio::SetVolume(HSTREAM target, float Vol)
{
	BASS_ChannelSetAttribute(target, BASS_ATTRIB_VOL, Vol);
}

HFX BassAudio::SetFX(HSTREAM target, DWORD type)
{
	return BASS_ChannelSetFX(target, type, 0);
}

void BassAudio::ResetChannelEffects(DWORD channel)
{
	// 获取当前通道标志
	DWORD flags = BASS_ChannelFlags(channel, 0, 0);

	// 移除所有FX相关标志
	flags &= ~(BASS_SAMPLE_FX);

	// 应用新标志
	BASS_ChannelFlags(channel, flags, BASS_SAMPLE_FX);
}