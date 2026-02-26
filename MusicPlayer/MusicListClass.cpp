#include"MusicListClass.h"

std::string extractFileName(const std::string& filePath) {
	fs::path path(filePath);
	return path.filename().string();
}

std::wstring MusicPlayList::UTF8ToWide(const std::string& utf8)
{
	int len = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, NULL, 0);
	std::wstring wide(len, 0);
	MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, &wide[0], len);
	return wide;
}

void MusicPlayList::Init(std::string root_name)
{
	this->root.name = root_name;
	ImageService::Set_flip_vertically(true);
	BassAudio::Initialize();
	LoadList();
}

void MusicPlayList::Reload()
{
	BASS_StreamFree(data);
	ReleaseFileTree();
	this->list.clear();
	this->texlist.clear();
	this->LoadList();
}

void MusicPlayList::Release()
{
	BASS_StreamFree(data);
	ReleaseFileTree();
}

void MusicPlayList::LoadList()
{
	std::ifstream ifs;
	ifs.open(INFOFILE, std::ios::in);
	std::string line;
	HstreamListObj fo;
	std::vector<std::filesystem::path>li;
	while (std::getline(ifs, line))
	{
		this->InfoData.emplace_back(line);
		if (line == "end")
		{
			break;
		}
		if (!FileService::isDirectoryExists(line))
		{
			continue;
		}
		FileTree_Dictory* dir =new FileTree_Dictory(line);
		datapath.emplace_back(line);
		FileService::get_files_by_extension(line, li, ".mp3");
		for (auto i : li)
		{
			if (find(list.begin(), list.end(), i.string().c_str()) != list.end())
			{
				continue;
			}
			fo.path = i.string();
			HSTREAM data = BASS_StreamCreateFile(FALSE, fo.path.c_str(), 0, 0, 0);
			BASS_ChannelGetAttribute(data, BASS_ATTRIB_FREQ, &fo.originalFreq);
			fo.length = BASS_ChannelGetLength(data, BASS_POS_BYTE);
			if (!data)
			{
				MessageSerivce::ErrorMessageBox1(TEXT("ERROR"), TEXT("ÎÄ¼þ¼ÓÔØ´íÎó"));
			}
			else
			{
				BASS_StreamFree(data);
				list.emplace_back(fo);
				dir->children.emplace_back(new FileTree_File(fo.path, list.size() - 1));
				//std::cout <<fo.path<<"  "<< dir->children[dir->children.size() - 1]->name << std::endl;
			}
		}
		this->root.children.emplace_back(dir);
	}
	TextureListObj tlo;
	{
		//auto
		tlo.path = AUTOGRAPH;
		tlo.InitTextureObj();
		tlo.load(AUTOGRAPH);
		this->texlist.emplace_back(tlo);

	}

	while (std::getline(ifs, line))
	{
		this->InfoData.emplace_back(line);
		if (line == "end")
		{
			break;
		}

		if (!FileService::isFileExists(line))
		{
			continue;
		}
		if (find(texlist.begin(), texlist.end(), line) != texlist.end())
		{
			continue;
		}
		tlo.path = line;
		tlo.InitTextureObj();
		tlo.load(line);
		this->texlist.emplace_back(tlo);
	}
	ifs.close();
	
	CPDataToBack();

}

void PlayerInfo::LoadFromDisk()
{
	stream.open(PLAYERINFO,std::ios::in);
	stream >> mainStyle;
	stream >> value;
	stream >> radius;
	stream >> scale;
	stream >> volume;
	stream >> ClearColor.x >> ClearColor.y >> ClearColor.z >> ClearColor.w;

	ImVec4 col;
	for (int i = 0; i < mColors.size(); i++)
	{
		stream >> col.x >> col.y >> col.z >> col.w;
		mColors[i] = col;
	}
	stream >> IsOpenConsole;
	stream.close();

}

void PlayerInfo::SaveIntoDisk()
{

	stream.open(PLAYERINFO, std::ios::out);
	stream.clear();
	stream << mainStyle <<ENDL;
	stream << value << ENDL;
	stream << radius << ENDL;
	stream << scale << ENDL;
	stream << volume << ENDL;
	stream << ClearColor.x <<" " << ClearColor.y << " " << ClearColor.z << " " << ClearColor.w << ENDL;

	for (int i = 0; i < mColors.size(); i++)
	{
		stream << mColors[i].color.x << " " << mColors[i].color.y 
			<< " " << mColors[i].color.z << " " << mColors[i].color.w<<ENDL;
	}
	stream << IsOpenConsole<<ENDL;
	stream.close();
}
