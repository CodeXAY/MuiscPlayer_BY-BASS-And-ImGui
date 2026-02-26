#include"tools/GameTimer.h"
#include"Framework.h"
/*
* data
*/
#include "./imgui-glfw/Include/imgui.h"
#include "./imgui-glfw/Include/imgui_impl_glfw.h"
#include "./imgui-glfw/Include/imgui_impl_opengl3.h"
#include "./imgui-glfw/Include/imgui_internal.h"
#include "./imgui-glfw/Include/imstb_textedit.h"
#if defined(_MSC_VER) && (_MSC_VER >= 1900) && !defined(IMGUI_DISABLE_WIN32_FUNCTIONS)
#pragma comment(lib, "legacy_stdio_definitions")
#endif

#define IMGUI_INFO "IMGUI_INFO"


namespace Square
{

    float Data[] = {
        // positions          // texture coords
         0.5f,  0.5f, 0.0f,   1.0f, 1.0f, // top right
         0.5f, -0.5f, 0.0f,   1.0f, 0.0f, // bottom right
        -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, // bottom left
        -0.5f,  0.5f, 0.0f,   0.0f, 1.0f  // top left 
    };
    unsigned int Index[] = {
        0, 1, 3, // first triangle
        1, 2, 3  // second triangle
    };

    unsigned int VAO = 0, VBO = 0, EBO = 0;

}




void Framework::SpecialKeyboardInputProcess()
{
    for (auto i : QuickKeyList)
    {
        if (i->check())
        {
            i->Do();
        }
    }
}

void Framework::EditColors()
{
    ImGui::SetWindowSize(ImVec2(600, 600));
    if (ImGui::BeginMenu(u8tochar(u8"------------主题色------------")))
    {
        if (ImGui::MenuItem("Dark"))
        {
            ImGui::StyleColorsDark();
            pRes.mainStyle = 1;
            for (int i = 0; i < pRes.mColors.size(); i++)
            {
                pRes.mColors[i].color = style->Colors[pRes.mColors[i].type];
                
            }

        }

        if (ImGui::MenuItem("Light"))
        {
            ImGui::StyleColorsLight();
            pRes.mainStyle = 2;
            for (int i = 0; i < pRes.mColors.size(); i++)
            {
                pRes.mColors[i].color = style->Colors[pRes.mColors[i].type];
               
            }
        }

        if (ImGui::MenuItem("Classic"))
        {
            ImGui::StyleColorsClassic();
            pRes.mainStyle = 0;
            for (int i = 0; i < pRes.mColors.size(); i++)
            {
                pRes.mColors[i].color = style->Colors[pRes.mColors[i].type];
                
            }
        }
        ImGui::EndMenu();
    }
    for (int i = 0; i < pRes.mColors.size(); i++)
    {
        ImGui::ColorEdit4(pRes.mColors[i].name.c_str(), pRes.mColors[i].get());
    }

}

string Framework::StdStringToUTF8(const string str)
{
    int nwLen = ::MultiByteToWideChar(CP_ACP, 0, str.c_str(), -1, NULL, 0);

    wchar_t* pwBuf = new wchar_t[nwLen + 1];
    ZeroMemory(pwBuf, nwLen * 2 + 2);

    ::MultiByteToWideChar(CP_ACP, 0, str.c_str(), str.length(), pwBuf, nwLen);

    int nLen = ::WideCharToMultiByte(CP_UTF8, 0, pwBuf, -1, NULL, NULL, NULL, NULL);

    char* pBuf = new char[nLen + 1];
    ZeroMemory(pBuf, nLen + 1);

    ::WideCharToMultiByte(CP_UTF8, 0, pwBuf, nwLen, pBuf, nLen, NULL, NULL);

    std::string retStr(pBuf);

    delete[]pwBuf;
    delete[]pBuf;

    pwBuf = NULL;
    pBuf = NULL;

    return retStr;
}

inline float Framework::GetPositionPercentage(QWORD totalBytes, QWORD bytePos)
{
    // 计算百分比（避免除以零）
    if (totalBytes > 0) {
        return static_cast<float>(bytePos) / totalBytes * 100.0f;
    }
    return 0.0f;
}

Framework::Framework()
{
    this->window = nullptr;
    this->IsClose = false;
    this->height = 0;
    this->weight = 0;
    this->io = nullptr;
    this->IsHaveDataPlaying = false;
    this->Status_Editor = false;
    this->Status_ChangeBox = false;
    this->Status_ColorBox = false;
    //ImGuiCol_WindowBg: 窗口背景颜色。
    //ImGuiCol_ChildBg : 子窗口背景颜色（用于嵌套的子窗口）。
    //ImGuiCol_PopupBg : 弹出窗口背景颜色（如菜单、组合框等弹出内容）。
    //ImGuiCol_Border : 边框颜色。
    //ImGuiCol_FrameBg : 框架背景颜色（如输入框、选择框等）。
    //ImGuiCol_FrameBgHovered : 鼠标悬停时框架背景颜色。
    //ImGuiCol_FrameBgActive : 框架处于活动状态时的颜色（如点击后）。
    //ImGuiCol_TitleBg : 窗口标题栏背景颜色。

        //this->ColorKey2.emplace(make_pair<string, ColorObj>("ImGuiCol_Text", ColorObj("文本颜色")));
        //this->ColorKey2.emplace(make_pair<string, ColorObj>("ImGuiCol_WindowBg", ColorObj("窗口背景颜色")));
        //this->ColorKey2.emplace(make_pair<string, ColorObj>("ImGuiCol_Border", ColorObj("边框颜色")));
        //this->ColorKey2.emplace(make_pair<string, ColorObj>("ImGuiCol_FrameBg", ColorObj("框架背景颜色（如输入框、选择框等）")));
        //this->ColorKey2.emplace(make_pair<string, ColorObj>("ImGuiCol_TitleBg", ColorObj("窗口标题栏背景颜色")));

    Sign_LastMusic = false;
    Sign_NextMusic = false;
    QuickKeyShow = false;
    Sign_MusicActiveChange = false;
    Sign_ChangeShowWindow = true;

    ;;// LoadInfo();

    pRes.mColors.emplace_back(ColorObj(u8tochar(u8"窗口背景颜色"), ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0)));
    pRes.mColors.emplace_back(ColorObj(u8tochar(u8"按键空闲颜色"), ImGuiCol_Button, ImVec4(0, 0, 0, 0)));
    pRes.mColors.emplace_back(ColorObj(u8tochar(u8"文本颜色"), ImGuiCol_Text, ImVec4(0, 0, 0, 0)));
    pRes.mColors.emplace_back(ColorObj(u8tochar(u8" 框架背景颜色（如输入框、选择框等）"), ImGuiCol_FrameBg, ImVec4(0, 0, 0, 0)));


    pRes.LoadFromDisk();

    this->QuickKeyList.emplace_back(new KEYLIST());
    QuickKeyList[0]->set(ImGuiKey_LeftCtrl);
    QuickKeyList[0]->set(ImGuiKey_LeftAlt);
    QuickKeyList[0]->set(ImGuiKey_LeftArrow);
    QuickKeyList[0]->setTitle("上一首 左Ctrl+左Alt+左箭头");
    QuickKeyList[0]->setCallBackFun([this]() {
        this->Sign_LastMusic = true;
        });

    this->QuickKeyList.emplace_back(new KEYLIST());
    QuickKeyList[1]->set(ImGuiKey_LeftCtrl);
    QuickKeyList[1]->set(ImGuiKey_LeftAlt);
    QuickKeyList[1]->set(ImGuiKey_RightArrow);
    QuickKeyList[1]->setTitle("上一首 左Ctrl+左Alt+右箭头");
    QuickKeyList[1]->setCallBackFun([this]() {
        this->Sign_NextMusic = true;
        });

    this->QuickKeyList.emplace_back(new KEYLIST());
    QuickKeyList[2]->set(ImGuiKey_LeftCtrl);
    QuickKeyList[2]->set(ImGuiKey_LeftAlt);
    QuickKeyList[2]->set(ImGuiKey_P);
    QuickKeyList[2]->setTitle("切换播放状态 左Ctrl+左Alt+P");
    QuickKeyList[2]->setCallBackFun([this]() {
        this->Sign_MusicActiveChange = !Sign_MusicActiveChange;
        });

    this->QuickKeyList.emplace_back(new KEYLIST());
    QuickKeyList[3]->set(ImGuiKey_LeftCtrl);
    QuickKeyList[3]->set(ImGuiKey_LeftShift);
    QuickKeyList[3]->set(ImGuiKey_Q);
    QuickKeyList[3]->setTitle("显示快捷键 左Ctrl+左Shift+Q");
    QuickKeyList[3]->setCallBackFun([this]() {
        this->QuickKeyShow = !QuickKeyShow;
        });
}

bool Framework::Initialize(UINT w = 1200, UINT h = 520, string t = "title")
{
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit())
        return -1;
    // GL 3.0 + GLSL 130
    const char* glsl_version = "#version 330";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);  // 3.2+ only
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);            // 3.0+ only

    // Create window with graphics context
    this->window = glfwCreateWindow(w, h, t.c_str(), nullptr, nullptr);
    if (window == nullptr)
        return -1;
    glfwMakeContextCurrent(window);

    // 初始化 GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "GLAD 初始化失败" << std::endl;
        glfwTerminate();
        return -1;
    }
    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = IMGUI_INFO;
    this->io = &ImGui::GetIO(); /*(void)io;*/
    
    io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io->ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
    io->ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // Enable Docking
    io->ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;       // Enable Multi-Viewport / Platform Windows

    switch (pRes.mainStyle)
    {
    case 0:
        ImGui::StyleColorsClassic();
        break;
    case 1:
        ImGui::StyleColorsDark();
        break;
    case 2:
        ImGui::StyleColorsLight();
        break;
    }

    style = &ImGui::GetStyle();
    UpdateColors();
    

    //ImGui::StyleColorsClassic();
    
    


    
    
    //UpdateColors();



    io->ConfigInputTextCursorBlink = true;                  // 启用光标闪烁

    if (io->ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        style->WindowRounding = 0.0f;
        style->Colors[ImGuiCol_WindowBg].w = 1.0f;
    }
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);
    ImFont* font = io->Fonts->AddFontFromFileTTF
    (
        "C:/Windows/Fonts/msyh.ttc",
        25,
        nullptr,
        io->Fonts->GetGlyphRangesChineseFull()
    );
    IM_ASSERT(font != nullptr);
    this->LoadResource();
    return 1;
}

void Framework::InitVertexData()
{
    glGenVertexArrays(1, &Square::VAO);
    glGenBuffers(1, &Square::VBO);
    glGenBuffers(1, &Square::EBO);
    glBindVertexArray(Square::VAO);
    glBindBuffer(GL_ARRAY_BUFFER, Square::VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(Square::Data), Square::Data, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, Square::EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(Square::Index), Square::Index, GL_STATIC_DRAW);
    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // texture attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

void Framework::InitShaderData()
{
    this->shader.Create("VertexShader.GLSL", "FragmentShader.GLSL");
    shader.use();
    shader.setInt("texture1", 0);
}


void Framework::ReleaseNowMusic()
{
    BASS_ChannelRemoveFX(list.data, list.reverbFX);
    list.reverbFX = HFX();
    BASS_StreamFree(list.data);
}


void Framework::LoadNext(int next)
{
    list.data = BASS_StreamCreateFile(FALSE, list.list[next].path.c_str(), 0, 0, 0);
}

void Framework::RanderLoop()
{
    glEnable(GL_DEPTH_TEST);
    DWORD status;
    if (list.list.size() > 0)
    {
        this->IsHaveDataPlaying = true;
        list.data = BASS_StreamCreateFile(FALSE, list.list[MusicObjNow].path.c_str(), 0, 0, 0);
        BassAudio::PlayChannel(list.data);
        BassAudio::Pause(list.data); 
        //CR.lock.lock();
        //CR.input.emplace_back("读取完成：\n");
        //CR.input.emplace_back("文件夹读取：\n");
        //for (auto i : list.datapath)
        //{
        //    CR.input.emplace_back(i+"\n");
        //}
        //CR.input.push_back("音频文件读取：\n");
        //for (auto i : list.list)
        //{
        //    CR.input.emplace_back(i.path + "\n");
        //}
        //CR.input.push_back("封面图片文件读取：\n");
        //for (auto i : list.texlist)
        //{
        //    CR.input.emplace_back(i.path + "\n");
        //}
        //CR.input.emplace_back("\n");
        //CR.lock.unlock();

    }
    else
    {
        CR.lock.lock();
        CR.input.emplace_back("无文件读取\n");
        CR.lock.unlock();
        this->IsHaveDataPlaying = false;
        pause = true;
    }

    GameTimer timeCounter;
    ImGuiTreeNodeFlags flags;
    isFirst = true;
    string *buffer;
    //EnterDown = false;
    //lastFramActive_Enter = false;

    const ImGuiWindowFlags flag_childwindow = ImGuiWindowFlags_NoDocking |
        ImGuiWindowFlags_NoResize;

    ColorObj *coltemp;

    CR.lock.lock();
    CR.input.emplace_back("初始化完成，正常启动\n");

    CR.lock.unlock();

    while (!glfwWindowShouldClose(window) && !IsClose)
    {
        Sign_LastMusic = false;
        Sign_NextMusic = false;
        Sign_MusicActiveChange = false;

        this->SpecialKeyboardInputProcess();
        //lastFramActive_TerminalWindow = ImGui::IsKeyDown(ImGuiKey_LeftCtrl) && ImGui::IsKeyDown(ImGuiKey_LeftAlt)
        //    && ImGui::IsKeyDown(ImGuiKey_T);
        //lastFramActive_Enter = ImGui::IsKeyDown(ImGuiKey_Enter);
        //pos = BASS_ChannelGetPosition(list.list[MusicObjNow].data, BASS_POS_BYTE);
        //progress = GetPositionPercentage(list.list[MusicObjNow].length, pos);
        //status = BASS_ChannelIsActive(list.list[MusicObjNow].data);
         
        if (IsHaveDataPlaying)
        {
            pos = BASS_ChannelGetPosition(list.data, BASS_POS_BYTE);
            progress = GetPositionPercentage(list.list[MusicObjNow].length, pos);
            status = BASS_ChannelIsActive(list.data);
        }


        
        if (IsHaveDataPlaying&&!(status == BASS_ACTIVE_PLAYING || status == BASS_ACTIVE_STALLED) && !pause)
        {

            BASS_ChannelSlideAttribute(list.data, BASS_ATTRIB_VOL, 0.0f, 1 * 500);
            //BASS_ChannelSlideAttribute(list.list[MusicObjNow].data, BASS_ATTRIB_VOL, 0.0f, 1 * 500);

            // 等待淡出完成
            Sleep(static_cast<DWORD>(1 * 500));

            // 停止并释放当前音频
            BASS_ChannelStop(list.data);
            BASS_ChannelSetPosition(list.data, 0, BASS_POS_BYTE);
            //BASS_ChannelStop(list.list[MusicObjNow].data);
            //BASS_ChannelSetPosition(list.list[MusicObjNow].data, 0, BASS_POS_BYTE);
            ReleaseNowMusic();
            //BASS_StreamFree(list.list[MusicObjNow].data);

            //MusicObjNow++;
            if (MusicObjNow == list.list.size() - 1)
            {
                MusicObjNow = 0;
            }
            else
            {
                MusicObjNow++;
            }
            LoadNext(MusicObjNow);
            BassAudio::PlayChannel(list.data);
            BassAudio::SetPitch(list.data, musicplayrate * list.list[MusicObjNow].originalFreq);
            BassAudio::SetVolume(list.data, pRes.volume);
            //BassAudio::PlayChannel(list.list[MusicObjNow].data);
            //BassAudio::SetPitch(list.list[MusicObjNow].data, musicplayrate * list.list[MusicObjNow].originalFreq);
            //BassAudio::SetVolume(list.list[MusicObjNow].data, volume);
            //musicplayrate = 1.0f;
            pause = 1;
            progress = 0;

        }
        timeCounter.Start();

        LoopBegin();


        dockspaceID = ImGui::GetID("##ui.dock_space");
        viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGui::SetNextWindowViewport(viewport->ID);

        // 压入样式设置
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);            // 无边框
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f)); // 无边界
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);              // 无圆角



        ImGui::Begin(u8tochar(UI_DOCK_WINDOW), 0, windowFlags); // 开始停靠窗口
        ImGui::PopStyleVar(3);


        if (this->io->ConfigFlags & ImGuiConfigFlags_DockingEnable) { // 判断是否开启停靠
            // 判断是否有根节点，防止一直重建
            if (!ImGui::DockBuilderGetNode(dockspaceID)) {
                // 移除根节点
                ImGui::DockBuilderRemoveNode(dockspaceID);

                // 创建根节点
                ImGuiID root = ImGui::DockBuilderAddNode(dockspaceID, ImGuiDockNodeFlags_None);

                // 设置根节点位置大小
                ImGui::DockBuilderSetNodePos(root, { 0.0f, 0.0f });
                ImGui::DockBuilderSetNodeSize(root, ImGui::GetWindowSize());

                // 分割停靠空间

                // 根节点分割左节点
                ImGuiID leftNode = ImGui::DockBuilderSplitNode(root, ImGuiDir_Left, 0.25f, nullptr, &root);

                // 根节点分割右节点
                ImGuiID rightNode = ImGui::DockBuilderSplitNode(root, ImGuiDir_Right, 0.25f / 0.75f, nullptr, &root);

                // 根节点分割下节点
                ImGuiID bottomNode = ImGui::DockBuilderSplitNode(root, ImGuiDir_Down, 0.2f, nullptr, &root);

                // 左节点分割上下节点
                ImGuiID leftTopNode, leftBottomNode;
                ImGui::DockBuilderSplitNode(leftNode, ImGuiDir_Up, 0.7f, &leftTopNode, &leftBottomNode);

                // 设置节点属性

                // 禁止其他窗口/节点分割根节点
                // ImGui::DockBuilderGetNode(dockspaceID)->LocalFlags |= ImGuiDockNodeFlags_NoDockingSplit;

                // 设置分割到最后的根节点隐藏标签栏
                ImGui::DockBuilderGetNode(root)->LocalFlags |= ImGuiDockNodeFlags_HiddenTabBar;

                // 设置节点停靠窗口
                ImGui::DockBuilderDockWindow(u8tochar(UI_LIST_BOX), leftTopNode);     // 左上节点
                ImGui::DockBuilderDockWindow(u8tochar(UI_PROPERTY_BOX), leftBottomNode); // 左下节点
                ImGui::DockBuilderDockWindow(u8tochar(UI_TOOL_BOX), rightNode);          // 右边节点

                ImGui::DockBuilderDockWindow(u8tochar(UI_CONTROL_BOX), bottomNode);      // 下面节点同时停靠两个窗口

                ImGui::DockBuilderDockWindow(u8tochar(UI_VIEW_BOX), root); // 观察窗口平铺“客户区”，停靠的节点是 CentralNode

                // 结束停靠设置
                ImGui::DockBuilderFinish(dockspaceID);

                // 设置焦点窗口
                ImGui::SetWindowFocus(u8tochar(UI_VIEW_BOX));
            }

            // 创建停靠空间
            ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
            ImGui::PushStyleColor(ImGuiCol_DockingEmptyBg, ImVec4(0.0f,0,0,0));
            ImGui::DockSpace(dockspaceID, ImVec2(0.0f, 0.0f));
            ImGui::PopStyleVar();
            ImGui::PopStyleColor();
        }

        ImGui::End(); // 结束停靠窗口


        // list
        if ( ImGui::Begin(u8tochar(UI_LIST_BOX))&&this->Sign_ChangeShowWindow) {


                ImGui::Text(u8tochar(u8"找到歌曲共[%d]首：(点击切换歌曲)"), list.list.size());
                for (int i = 0; i < list.list.size(); i++)
                {

                    if (ImGui::Button(StdStringToUTF8(extractFileName(list.list[i].path).c_str()).c_str()))
                    {
                        if (i != MusicObjNow)
                        {
                            BASS_ChannelSlideAttribute(list.data, BASS_ATTRIB_VOL, 0.0f, 1 * 500);

                            // 等待淡出完成
                            Sleep(static_cast<DWORD>(500));

                            // 停止并释放当前音频
                            BASS_ChannelStop(list.data);
                            BASS_ChannelSetPosition(list.data, 0, BASS_POS_BYTE);
                            ReleaseNowMusic();
                            MusicObjNow = i;
                            LoadNext(i);
                            BassAudio::PlayChannel(list.data);
                            BassAudio::SetPitch(list.data, musicplayrate * list.list[MusicObjNow].originalFreq);
                            //musicplayrate = 1.0f;
                            BassAudio::SetVolume(list.data, pRes.volume);
                            pause = 0;
                            progress = 0;
                        }

                    }
                }

                ImGui::End();
        }
        else {
            flags = ImGuiTreeNodeFlags_NoTreePushOnOpen;

            for (int i = 0; i < list.root.children.size(); i++)
            {
                if (ImGui::BeginMenu(StdStringToUTF8(extractFileName(list.root.children[i]->name)).c_str()))
                {
                    for (int j = 0; j < list.root.children[i]->children.size(); j++)
                    {
                        //ImGui::Text(u8tochar(u8"音频: "));
                        //ImGui::SameLine();
                        buffer = &list.root.children[i]->children[j]->name;
                        if (ImGui::MenuItem(StdStringToUTF8(extractFileName(*buffer)).c_str())) 
                            //StdStringToUTF8(extractFileName(buffer->size()>10?buffer->substr(10):buffer->substr(buffer->size()))).c_str()))
                        {
                            if (list.root.children[i]->children[j]->index != MusicObjNow)
                            {
                                BASS_ChannelSlideAttribute(list.data, BASS_ATTRIB_VOL, 0.0f, 1 * 500);

                                // 等待淡出完成
                                Sleep(static_cast<DWORD>(500));

                                // 停止并释放当前音频
                                BASS_ChannelStop(list.data);
                                BASS_ChannelSetPosition(list.data, 0, BASS_POS_BYTE);
                                ReleaseNowMusic();
                                MusicObjNow = list.root.children[i]->children[j]->index;
                                LoadNext(MusicObjNow);
                                BassAudio::PlayChannel(list.data);
                                BassAudio::SetPitch(list.data, musicplayrate * list.list[MusicObjNow].originalFreq);
                                //musicplayrate = 1.0f;
                                BassAudio::SetVolume(list.data, pRes.volume);
                                pause = 0;
                                progress = 0;
                            }
                        }

                    }
                    ImGui::EndMenu();
                }
            }
            ImGui::EndChild();
        }
        

        // 属性
        if (ImGui::Begin(u8tochar(UI_PROPERTY_BOX))) {

            ImGui::Text(u8tochar(u8"从以下文件夹下搜索音频:"));

            for (auto i : list.datapath)
            {
                ImGui::Text(StdStringToUTF8(i).c_str());
            }
            ImGui::End();
        }

        if (this->QuickKeyShow)
        {
            if (ImGui::Begin(u8tochar(u8"快捷键列表")))
            {
                ImGui::SetWindowSize(ImVec2(800, 600));

                for (auto i : QuickKeyList)
                {
                    ImGui::Text(StdStringToUTF8(i->getTitle()).c_str());

                }

            }
            ImGui::End();
        }


        // 控制
        if (ImGui::Begin(u8tochar(UI_CONTROL_BOX))) {
            if (!IsHaveDataPlaying)
            {
                ImGui::Text(StdStringToUTF8("无文件读取").c_str());
            }
            else
            {
                ImGui::Text(StdStringToUTF8("正在播放中: %s").c_str(), StdStringToUTF8(extractFileName(list.list[MusicObjNow].path)).c_str());
                ImGui::Text(u8tochar(u8"状态:% s"), u8tochar(!pause ? u8"播放中" : u8"暂停中"));

                if (ImGui::SliderFloat(u8tochar(u8"音量"), &pRes.volume, 0, 1.0f))
                {
                    BassAudio::SetVolume(list.data, pRes.volume);
                    //BassAudio::SetVolume(list.list[MusicObjNow].data, volume);
                }
                ImGui::SameLine();
                if (ImGui::Button(u8tochar(u8"重置音量")))
                {
                    pRes.volume = 0.5f;
                    /*BassAudio::SetVolume(list.list[MusicObjNow].data, volume);*/
                    BassAudio::SetVolume(list.data, pRes.volume);
                }

                if (ImGui::SliderFloat(u8tochar(u8"速度"), &musicplayrate, 0.5f, 2.0f))
                {
                    BassAudio::SetPitch(list.data, musicplayrate * list.list[MusicObjNow].originalFreq);

                    //BassAudio::SetPitch(list.list[MusicObjNow].data, musicplayrate * list.list[MusicObjNow].originalFreq);
                }
                ImGui::SameLine();
                if (ImGui::Button(u8tochar(u8"重置速度")))
                {
                    musicplayrate = 1.0f;
                    BassAudio::SetPitch(list.data, musicplayrate * list.list[musicplayrate].originalFreq);

                    //BassAudio::SetPitch(list.list[MusicObjNow].data, musicplayrate * list.list[musicplayrate].originalFreq);
                }
                //进度控制
                if (ImGui::SliderFloat(u8tochar(u8"进度 (%)"), &progress, 0.0f, 100.0f))
                {

                    // 计算目标位置
                    QWORD targetPos = static_cast<QWORD>(list.list[MusicObjNow].length * (progress / 100.0));

                    BASS_ChannelSetPosition(list.data, targetPos, BASS_POS_BYTE);
                }

                if (ImGui::Button(u8tochar(u8"上一首")) || Sign_LastMusic)
                {
                    BASS_ChannelSlideAttribute(list.data, BASS_ATTRIB_VOL, 0.0f, 1 * 500);

                    // 等待淡出完成
                    Sleep(static_cast<DWORD>(1 * 500));

                    // 停止并释放当前音频
                    BASS_ChannelStop(list.data);
                    BASS_ChannelSetPosition(list.data, 0, BASS_POS_BYTE);
                    ReleaseNowMusic();
                    //BASS_StreamFree(list.list[MusicObjNow].data);
                    if (MusicObjNow <= 0)
                    {
                        MusicObjNow = list.list.size() - 1;
                    }
                    else
                    {
                        MusicObjNow--;
                    }
                    LoadNext(MusicObjNow);
                    BassAudio::PlayChannel(list.data);
                    BassAudio::SetPitch(list.data, musicplayrate * list.list[MusicObjNow].originalFreq);
                    //musicplayrate = 1.0f;
                    BassAudio::SetVolume(list.data, pRes.volume);
                    pause = 0;
                    progress = 0;
                }
                ImGui::SameLine();
                if (ImGui::Button(u8tochar(u8"暂停/播放")) || this->Sign_MusicActiveChange)/*u8tochar(!pause ? u8"暂停" : u8"播放"))*/
                {
                    pause = !pause;
                    if (pause)
                    {
                        BassAudio::Pause(list.data);
                    }
                    else
                    {
                        BassAudio::PlayChannel(list.data);
                    }
                }
                ImGui::SameLine();
                if (ImGui::Button(u8tochar(u8"下一首")) || Sign_NextMusic)
                {
                    BASS_ChannelSlideAttribute(list.data, BASS_ATTRIB_VOL, 0.0f, 500);

                    // 等待淡出完成
                    Sleep(static_cast<DWORD>(500));

                    // 停止并释放当前音频
                    BASS_ChannelStop(list.data);
                    BASS_ChannelSetPosition(list.data, 0, BASS_POS_BYTE);
                    //BASS_StreamFree(list.list[MusicObjNow].data);
                    ReleaseNowMusic();
                    //MusicObjNow++;
                    if (MusicObjNow == list.list.size() - 1)
                    {
                        MusicObjNow = 0;
                    }
                    else
                    {
                        MusicObjNow++;
                    }
                    LoadNext(MusicObjNow);
                    BassAudio::PlayChannel(list.data);
                    BassAudio::SetPitch(list.data, musicplayrate * list.list[MusicObjNow].originalFreq);
                    BassAudio::SetVolume(list.data, pRes.volume);
                    //musicplayrate = 1.0f;
                    pause = 0;
                    progress = 0;
                }
            }
           
            ImGui::End();
        }
        

        // 工具框
        if (ImGui::Begin(u8tochar(UI_TOOL_BOX))) {
            ImGui::SliderInt(reinterpret_cast <const char*>(u8"封面旋转速率"), &pRes.value, 0, 200);
            ImGui::SliderFloat(u8tochar(u8"封面圆形半径"), &pRes.radius, 0.3f, 0.5f);
            ImGui::SliderFloat(u8tochar(u8"封面缩放比例"), &pRes.scale, 1.5f, 1.8f);


            if (ImGui::BeginMenu(u8tochar(u8"选择封面图片")))
            {
                for (int i = 0; i < list.texlist.size(); i++)
                {
                    if (ImGui::MenuItem(StdStringToUTF8(extractFileName(list.texlist[i].path)).c_str()))
                    {
                        this->TextureObjNow = i;
                    }
                }

                ImGui::EndMenu();
            }


            ImGui::ColorEdit4(u8tochar(u8"封面背景颜色"), (float*)&pRes.ClearColor);

            if (ImGui::BeginMenu(u8tochar(u8"音效")))
            {
                //BASS_ChannelSetFX(streamHandle, BASS_FX_DX8_CHORUS, 0);     // 合唱效果
                //BASS_ChannelSetFX(streamHandle, BASS_FX_DX8_COMPRESSOR, 0); // 压缩效果
                //BASS_ChannelSetFX(streamHandle, BASS_FX_DX8_DISTORTION, 0); // 失真效果
                //BASS_ChannelSetFX(streamHandle, BASS_FX_DX8_FLANGER, 0);    // 镶边效果
                //BASS_ChannelSetFX(streamHandle, BASS_FX_DX8_GARGLE, 0);     // 人声特效
                //BASS_ChannelSetFX(streamHandle, BASS_FX_DX8_PARAMEQ, 0);    // 均衡器
                //BASS_ChannelSetFX(streamHandle, BASS_FX_DX8_PITCHSHIFT, 0); // 变调效果
                if (ImGui::MenuItem(u8tochar(u8"合唱效果")))
                {
                    //ResetChannelEffects(list.list[MusicObjNow].data);
                    BASS_ChannelRemoveFX(list.data, list.reverbFX);
                    list.reverbFX = BassAudio::SetFX(list.data, BASS_FX_DX8_CHORUS);

                }
                if (ImGui::MenuItem(u8tochar(u8"压缩效果")))
                {
                    BASS_ChannelRemoveFX(list.data, list.reverbFX);
                    list.reverbFX = BassAudio::SetFX(list.data, BASS_FX_DX8_COMPRESSOR);
                }
                if (ImGui::MenuItem(u8tochar(u8"均衡器")))
                {
                    BASS_ChannelRemoveFX(list.data, list.reverbFX);
                    list.reverbFX = BassAudio::SetFX(list.data, BASS_FX_DX8_PARAMEQ);
                }
                if (ImGui::MenuItem(u8tochar(u8"取消效果")))
                {
                    BASS_ChannelRemoveFX(list.data, list.reverbFX);
                }
                ImGui::EndMenu();
            }

            if (ImGui::Button(u8tochar(u8"以文件夹分类显示音频文件")))
            {
                this->Sign_ChangeShowWindow = !Sign_ChangeShowWindow;
            }

            if (ImGui::Button(u8tochar(u8"重新加载")))
            {
                list.datapath.clear();
                if (IsHaveDataPlaying)
                {
                    BassAudio::Pause(list.data);

                    BASS_ChannelRemoveFX(list.data, list.reverbFX);
                }
                pause = 1;
                list.Reload();
                MusicObjNow = 0;

                if (list.list.size() > 0)
                {
                    this->IsHaveDataPlaying = true;
                    list.data = BASS_StreamCreateFile(FALSE, list.list[MusicObjNow].path.c_str(), 0, 0, 0);
                    BassAudio::PlayChannel(list.data);
                    BassAudio::Pause(list.data);


                    //CR.lock.lock();
                    //CR.input.push_back("读取完成：\n");
                    //CR.input.push_back("文件夹读取：\n");
                    //for (auto i : list.datapath)
                    //{
                    //    CR.input.emplace_back(i);
                    //}
                    //CR.input.push_back("音频文件读取：\n");
                    //for (auto i : list.list)
                    //{
                    //    CR.input.emplace_back(i.path);
                    //}
                    //CR.input.push_back("封面图片文件读取：\n");
                    //for (auto i : list.texlist)
                    //{
                    //    CR.input.emplace_back(i.path);
                    //}
                    //CR.input.emplace_back("\n");
                    //CR.lock.unlock();
                }
                else
                {
                    CR.lock.lock();
                    CR.input.emplace_back("无文件读取\n");
                    CR.lock.unlock();
                    this->IsHaveDataPlaying = false;
                    pause = true;
                }

            }

            if (ImGui::Button(u8tochar(u8"色彩调整")))
            {
                this->Status_ColorBox = !Status_ColorBox;
            }



            if (ImGui::Button(u8tochar(u8"编辑info.ini")))
            {
                this->Status_Editor = true;
            }


            if (ImGui::Checkbox(u8tochar(u8"是否开启调试窗口(重启生效)"), &this->pRes.IsOpenConsole));


            if (ImGui::Button(u8tochar(u8"关闭")))
            {
                this->IsClose = true;
                glfwSetWindowShouldClose(this->window, GLFW_TRUE);
            }

            ImGui::End();
        }

        if (this->Status_ColorBox )
        {
            ImGui::Begin(u8tochar(u8"色彩调整"), 0, flag_childwindow);
            this->EditColors();


            if (ImGui::Button(u8tochar(u8"保存")))
            {
                pRes.SaveIntoDisk();
                UpdateColors();

            }
            if (ImGui::Button(u8tochar(u8"退出")))
            {
                for (int i = 0; i < pRes.mColors.size(); i++)
                {
                    pRes.mColors[i].BackUp();
                }
                this->Status_ColorBox = false;
            }


            ImGui::End();
        }

        if (this->Status_Editor )
        {
            ImGui::Begin(u8tochar(UI_INO_EDITOR)), 0, flag_childwindow;
            ImGui::SetWindowSize(ImVec2(800,700));
            //ImGui::Text(u8tochar(u8"文本编辑器"));
            if (ImGui::Button(u8tochar(u8"退出")))
            {
                list.CPBackToData();

                this->Status_Editor = false;
            }
            ImGui::SameLine();
            if (ImGui::Button(u8tochar(u8"保存(只会保存有效路径)")))
            {
                ofs.open(INFOFILE, ios::out);
                ofs.clear();
                for (int i = 0; i < list.InfoData.size(); i++)
                {
                    if (string(list.InfoData[i].data)!="end"&&!fs::exists(list.InfoData[i].data))
                    {
                        list.InfoData.erase(list.InfoData.begin() + i);
                        i--;
                        continue;
                    }
                    ofs << list.InfoData[i].data << ENDL;
                }
                ofs.close();
                CR.lock.lock();
                CR.input.emplace_back(INFOFILE + string("文件重写完成\n"));
                CR.lock.unlock();
                list.CPDataToBack();
                //strcpy_s(Backup_Edit, EditText);
            }
            ImGui::Columns(2, u8tochar(u8"编辑器"));
            ImGui::TextColored(ImVec4(83, 81, 191, 256), u8tochar(u8"音频目录: "));
            int i = 0;
            int j = 0;
            int k = 0;
            for (; i < list.InfoData.size(); i++)
            {
                j++;
                if (list.InfoData[i].data == string("end"))
                {
                    break;
                }
                ImGui::InputText((to_string(j) + "##Music").c_str(), list.InfoData[i].data, 31);


            }

            if (ImGui::Button(u8tochar(u8"添加##Music")))
            {
                list.InfoData.insert(list.InfoData.begin() + i, C32("new"));
                i++;
            }

            ImGui::SameLine();
            if (ImGui::Button(u8tochar(u8"删去空路径##Music")))
            {
                for (; k < i; k++)
                {
                    if (string(list.InfoData[k].data).size() == 0)
                    {
                        list.InfoData.erase(list.InfoData.begin() + k);
                        i--;
                        k--;
                    }
                }
            }


            i += 1;

            k = i;
            ImGui::NextColumn();


            ImGui::TextColored(ImVec4(256, 113, 191, 256), u8tochar(u8"封面图片: "));
            j = 0;
            for (; i < list.InfoData.size(); i++)
            {
                j++;
                if (list.InfoData[i].data == string("end"))
                {
                    break;
                }
                ImGui::InputText((to_string(j) + "##Cover").c_str(), list.InfoData[i].data, 31);
            }
            if (ImGui::Button(u8tochar(u8"添加##Cover")))
            {
                list.InfoData.insert(list.InfoData.begin() + i, C32("new"));
                i++;
            }
            ImGui::SameLine();
            if (ImGui::Button(u8tochar(u8"删去空路径##Cover")))
            {
                for (; k < i; k++)
                {
                    if (string(list.InfoData[k].data).size() == 0)
                    {
                        list.InfoData.erase(list.InfoData.begin() + k);
                        i--;
                        k--;
                    }
                }
            }
            //ImGui::InputTextMultiline("##editor", EditText, IM_ARRAYSIZE(EditText),
            //   ImVec2(-FLT_MIN, ImGui::GetTextLineHeight() * 20));
                
            ImGui::End();
        }
        // 观察窗口，背景设置透明，窗口后面就能进行本地 API 的绘制
        // 压入样式设置
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);            // 无边框
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f)); // 无边界
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);              // 无圆角
        //ImGui::SetNextWindowBgAlpha(0.0f); // 窗口 alpha 为 0，同样可以不显示背景

        ImVec2 mp = ImGui::GetMousePos();

        if (ImGui::Begin(u8tochar(UI_VIEW_BOX), 0, ImGuiWindowFlags_NoBackground)) { // 无背景窗口


            int display_w = g_viewportSize.x, display_h = g_viewportSize.y;
            glfwGetFramebufferSize(window, &display_w, &display_h);

            if (pause == 0)
            {
                coverRadius += timeCounter.DeltaTime() / 400;
                coverRadius = fmod(coverRadius, 360.0f);
            }

            glViewport(0, 0, display_w, display_h);
            //glViewport(ls.x,cs.y, display_w, display_h);
            glClearColor(pRes.ClearColor.x, pRes.ClearColor.y, pRes.ClearColor.z, pRes.ClearColor.w);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            glActiveTexture(GL_TEXTURE0);
            //用哪个激活哪个
            glBindTexture(GL_TEXTURE_2D, list.texlist[TextureObjNow].GLsign);
            shader.use();
            glm::mat4 model = glm::mat4(1.0f); // make sure to initialize matrix to identity matrix first
            glm::mat4 view = glm::mat4(1.0f);
            glm::mat4 projection = glm::mat4(1.0f);
            model = glm::rotate(model, glm::radians<float>(coverRadius) * pRes.value, glm::vec3(0.0f, 0.0f, 1.0f));
            //model = glm::rotate(model, glm::radians(-55.0f), glm::vec3(1.0f, 0.0f, 0.0f));
            view = glm::translate(view, glm::vec3(0.0f, 0.3f, -3.0f));
            view = glm::scale(view, glm::vec3(pRes.scale, pRes.scale, 0));
            projection = glm::perspective(glm::radians(45.0f), (float)display_w / (float)display_h, 0.1f, 100.0f);
            // retrieve the matrix uniform locations
            unsigned int modelLoc = glGetUniformLocation(shader.ID, "model");
            unsigned int viewLoc = glGetUniformLocation(shader.ID, "view");
            // pass them to the shaders (3 different ways)
            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
            glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);
            // note: currently we set the projection matrix each frame, but since the projection matrix rarely changes it's often best practice to set it outside the main loop only once.
            shader.setMat4("projection", projection);
            shader.setFloat("radius", pRes.radius);
            glBindVertexArray(Square::VAO);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }
        ImGui::End();
        ImGui::PopStyleVar(3); // 弹出样式设置
        LoopEnd();
    }


}


void Framework::LoopBegin()
{

    glfwPollEvents();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    //ImGui::PushStyleColor(ImGuiCol_Button, Color1);

}

void Framework::LoopEnd()
{
    //ImGui::PopStyleColor();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    if (io->ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        GLFWwindow* backup_current_context = glfwGetCurrentContext();
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        glfwMakeContextCurrent(backup_current_context);
    }

    glfwSwapBuffers(window);
}

void Framework::CloseAndRelease()
{

    pRes.SaveIntoDisk();
    glDeleteVertexArrays(1, &Square::VAO);
    glDeleteBuffers(1, &Square::VBO);
    glDeleteBuffers(1, &Square::EBO);
    this->ReleaseKeyList();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    if (IsHaveDataPlaying)
    {
        list.Release();
    }
        
    BassAudio::Release();
    glfwDestroyWindow(window);
    glfwTerminate();
}

void Framework::LoadResource()
{
    this->InitVertexData();
    this->InitList();
    this->InitShaderData();
}

std::string Framework::extractFileName(const std::string& filePath) {
    filesystem::path path(filePath);
    return path.filename().string();
}

std::wstring Framework::extractFileNameW(const std::wstring& filePath) {
    filesystem::path path(filePath);
    return path.filename();
}



void Framework::InitList()
{
    list.Init("root");
}

//void Framework::LoadInfo()
//{
//    //ifs.open(PLAYERINFO);
//    //ifs >> value;
//    //ifs >> radius;
//    //ifs >> scale;
//    //ifs >> volume;
//    //ifs >> clear_color.x >> clear_color.y >> clear_color.z >> clear_color.w;
//    //ifs >> mainStyle;
//    //ifs.close();
//
//}

//void Framework::SaveInfo()
//{
//    //ImGui::SaveIniSettingsToDisk(IMGUI_INFO);
//    //ofs.open(PLAYERINFO, ios::out);
//    //ofs.clear();
//    //ofs << value <<ENDL;
//    //ofs << radius << ENDL;
//    //ofs << scale << ENDL;
//    //ofs << volume << ENDL;
//    //ofs << clear_color.x <<" "<< clear_color.y <<" " << clear_color.z <<" " << clear_color.w << ENDL;
//    //ofs << mainStyle << ENDL;
//
//    //ofs.close();
//
//}


ImGuiIO* Framework::GetIOPoint()
{
    return io;
}

Framework* Framework::Create()
{
    return new Framework();
}

const char* Framework::u8tochar(const char8_t* str)
{
    return reinterpret_cast<const char*>(str);
}
const char* Framework::wchartochar(const wchar_t* str)
{
    return reinterpret_cast<const char*>(str);
}

void Framework::ReleaseKeyList()
{
    for (auto i : QuickKeyList)
    {
        delete i;
    }
}

void Framework::UpdateColors()
{
    //Color Update

    for (int i = 0; i < pRes.mColors.size(); i++)
    {
        this->style->Colors[pRes.mColors[i].type] = pRes.mColors[i].color;
        pRes.mColors[i].Update();
    }

}


