// z:\rtw\depts\prog\libraries\shared\rwstudio\game_framework\source\framework\Startup/startup.cpp
// Part: the frame-loop driver reached from the very beginning of the boot path (Linear_826A5A38).
#include <xtl.h>

extern void DevicePrint(const char* szMessage);   // retail 82299000

namespace Device
{
    BOOL Start(void* pMemoryFuncs);   // retail 8294D828 (Device.cpp)
    BOOL Stop();                      // retail 8294D908 (Device.cpp)
}

extern void sub_82930328(int nArg);   // retail 82930328 (called before Device::Start)
extern int sub_826A8B68();            // retail 826A8B68 (app start: sessions, front end, audio; startup.cpp)
extern void sub_82A9A988(int nArg);   // retail 82A9A988 (Massive ad client tick)
extern void sub_826A7698();           // retail 826A7698 ("Rendering" frame step)
extern void sub_826A72B0();           // retail 826A72B0 (shutdown of the game after the loop ends)

extern int g_nUnknown82DE4F3C;        // retail 82DE4F3C: set when the loop should exit
extern int g_nUnknown82DE4F30;        // retail 82DE4F30: non-zero when the free callback should run at exit
extern void* g_pfnUnknown82D07E38;    // retail 82D07E38: free callback

// retail 826A97C8 (PROVISIONAL name): graphics start, app start, frame loop until the exit flag, shutdown. Returns -1 on a
// failed start, 0 on a normal exit.
int Startup_Run_826A97C8()
{
    sub_82930328(1);
    if (Device::Start(0) == 0)
        DevicePrint("SKGraphicsStart Failed.");
    if (sub_826A8B68() == 0)
    {
        DevicePrint("SKAppStart Failed.");
        if (Device::Stop() == 0)
            DevicePrint("SKGraphicsStop Failed.");
        return -1;
    }
    do
    {
        sub_82A9A988(0);
        sub_826A7698();
    } while (g_nUnknown82DE4F3C == 0);
    sub_826A72B0();
    if (g_nUnknown82DE4F30 != 0)
        (*(void (**)())&g_pfnUnknown82D07E38)();
    if (Device::Stop() == 0)
        DevicePrint("SKGraphicsStop Failed.");
    return 0;
}
