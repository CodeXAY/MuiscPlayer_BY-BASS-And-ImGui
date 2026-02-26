#include"Framework.h"




static void ConsoleFunc(Framework* f);
thread* ConsoleThread;


int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR szCmdLine, int iCmdShow)
//int main()
{
    bool IsConsoleStart = false;

    Framework* fw = Framework::Create();
    if (fw->pRes.IsOpenConsole)
    {
        IsConsoleStart = true;
        ConsoleThread = new thread(ConsoleFunc, fw);
    }
    fw->hInstance = hInstance;
    if (fw->Initialize(1000, 700, "MusicPlayer -V1.2") <= 0)
    {
        return 1;
    }
    
    fw->RanderLoop();
    // Cleanup
    fw->CloseAndRelease();
    if (IsConsoleStart)
    {
        ConsoleThread->detach();
        delete ConsoleThread;
    }
    
    delete fw;
    return 0;
}

static void ConsoleFunc(Framework* f)
{
    AllocConsole();
    freopen_s(&f->ConsoleFile, "CONOUT$", "w", stdout);
    //freopen_s(&f->ConsoleFile, "CONOUT$", "r", stdin);
    while (!f->IsClose)
    {
        f->CR.lock.lock();

        if (f->CR.input.size() > 0)
        {
            for (int i = 0; i < f->CR.input.size(); i++)
            {
                printf("[OUTPUT] ");
                printf("%s", f->CR.input[i].c_str());
            }
            f->CR.input.clear();
        }
       
        f->CR.lock.unlock();
        Sleep(10);
    }

}