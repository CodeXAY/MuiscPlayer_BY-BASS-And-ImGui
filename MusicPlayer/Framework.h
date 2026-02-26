#pragma once
#ifndef __framework__h
#define __framework__h

#include"tools/ShaderObject.h"

#include"KeyboardService.h"
#include"MusicListClass.h"
#include"ConsoleResources.h"
#include<cmath>
#include<unordered_map>
#include<queue>
#include<thread>
#include<d3d11.h>
#define _USE_MATH_DEFINES

#define GL_SILENCE_DEPRECATION
//#include "./imgui-glfw/Include/glad/glad.h"
//#include "./imgui-glfw/Include/GLFW/glfw3.h" // Will drag system OpenGL headers
#include "./glm/glm/glm.hpp"
#include "./glm/glm/gtc/matrix_transform.hpp"
#include "./glm/glm/gtc/type_ptr.hpp"
using namespace std;
class Framework;


#include<vector>
#include<mutex>





class ConsoleResources
{
public:
    vector<string> input;
    //svector<string> output;
    mutex lock;
};

static void glfw_error_callback(int error, const char* description)
{
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
};

class Framework
{
private:
    Framework();
public:
    bool Initialize(UINT w, UINT h, string t);

    void InitVertexData();

    void InitShaderData();

    void RanderLoop();

    void LoopBegin();

    void LoopEnd();

    void CloseAndRelease();

    void LoadResource();

    void InitList();

    void  SpecialKeyboardInputProcess();

    void EditColors();

    string StdStringToUTF8(const string str);
    inline float GetPositionPercentage(QWORD totalBytes, QWORD bytePos);

    std::string extractFileName(const std::string& filePath);

    std::wstring extractFileNameW(const std::wstring& filePath);

    ImGuiIO* GetIOPoint();
    ImGuiStyle* style;
    static Framework* Create();
    void LoadNext(int next);
    void ReleaseNowMusic();
    const char* u8tochar(const char8_t*);
    const char* wchartochar(const wchar_t*);
    HINSTANCE hInstance;
    string title;
    UINT weight;
    UINT height;
    GLFWwindow* window;

    FILE* ConsoleFile;
    ConsoleResources CR;
    glm::ivec2 g_viewportSize;
    glm::ivec2 g_viewportPos;


   

    bool IsClose;
    deque<string>TerminalText;
    char TerminalBuffer[256];
    bool isFirst;
    bool IsHaveDataPlaying;
    vector<KEYLIST*>QuickKeyList;
    void ReleaseKeyList();

    bool Status_Editor;
    bool Status_ChangeBox;
    bool Status_ColorBox;

    void UpdateColors();


    bool Sign_LastMusic;
    bool Sign_NextMusic;
    bool QuickKeyShow;
    bool Sign_MusicActiveChange;
    bool Sign_ChangeShowWindow;

    //vector<Folder> folders;

    ifstream ifs;
    ofstream ofs;



    ImGuiIO* io;

    Shader shader;

    // 窗口的 ID 和 标题
    ImGuiID dockspaceID;
    const char8_t* UI_DOCK_WINDOW = u8"##ui.dock_window";
    const char8_t* UI_LIST_BOX = u8"播放列表##ui.list";
    const char8_t* UI_PROPERTY_BOX = u8"属性##ui.property";
    const char8_t* UI_TOOL_BOX = u8"设置##ui.tools";
    const char8_t* UI_CONTROL_BOX = u8"控制##ui.control";
    const char8_t* UI_VIEW_BOX = u8"##ui.view";
    const char8_t* UI_INO_EDITOR = u8"编辑##ui.editor";

   // Values<const char8_t*> _val;
    const ImGuiViewport* viewport;
    //int mainStyle;
    int MusicObjNow = 0;
    int TextureObjNow = 0;
    float deltaTime = 0.0f;	// time between current frame and last frame
    float lastFrame = 0.0f;
    //ImVec4 clear_color;//;= ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
    // float beginTime = glfwGetTime();

    //vector<ColorObj>mColors;
    //int value;// = 30;
    //float radius;;// = 0.5f;
    //float scale;// = 1.5f;
    //float volume;// = 0.5;

    PlayerInfo pRes;


    bool pause = 1;
    float musicplayrate = 1;
    float coverRadius = 0.0f;
    int windowFlags = ImGuiWindowFlags_NoDecoration            // 无标题栏、不可改变大小、无滚动条、不可折叠
        | ImGuiWindowFlags_NoMove                // 不可移动
        | ImGuiWindowFlags_NoBackground          // 无背景（背景透明）
        | ImGuiWindowFlags_MenuBar               // 菜单栏
        | ImGuiWindowFlags_NoDocking             // 不可停靠
        | ImGuiWindowFlags_NoBringToFrontOnFocus // 无法设置前台和聚焦
        | ImGuiWindowFlags_NoNavFocus            // 无法通过键盘和手柄聚焦
        ;
    QWORD pos;
    float progress = 0;

    MusicPlayList list;
};

#endif // !__framework__h