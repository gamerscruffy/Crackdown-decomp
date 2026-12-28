// z:\rtw\depts\prog\libraries\shared\rwstudio\game_framework\source\framework\Startup/startup.cpp
// Part: the frame-loop driver reached from the very beginning of the boot path (Linear_826A5A38).
#include <xtl.h>
#include "fundamental/cFile.h"
#include "fundamental/Memory.h"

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

extern wchar_t* sub_82382228(wchar_t* pBuffer, unsigned int nCount, const wchar_t* pFormat, ...); // retail 82382228
extern bool sub_8237AC08(const wchar_t* pPath);     // retail 8237AC08 cFile::DoesFileExist
extern void sub_826A5A90(wchar_t* pPath);           // retail 826A5A90
extern void sub_826A5EC8(const char* pSuffix, const char* pName); // retail 826A5EC8

extern char* g_pPrecacheNamesBegin; // retail 831A4654
extern char* g_pPrecacheNamesEnd;   // retail 831A4658
extern int g_bPrecaching82DE4FA4;   // retail 82DE4FA4

// retail 826A6460 (PROVISIONAL name): precaches the .dff of every name (0x400-byte entries) from the first one found.
void Startup_PrecacheDffs_826A6460()
{
    wchar_t szPath[0x400];
    g_bPrecaching82DE4FA4 = 1;
    for (char* p = g_pPrecacheNamesBegin; p != g_pPrecacheNamesEnd; p += 0x400)
    {
        sub_82382228(szPath, 0x400, L"%S%S.dff", p, "global");
        if (sub_8237AC08(szPath))
            break;
    }
    sub_826A5A90(szPath);
    for (char* q = g_pPrecacheNamesBegin; q != g_pPrecacheNamesEnd; q += 0x400)
        sub_826A5EC8("global", q);
    g_bPrecaching82DE4FA4 = 0;
}

extern char* g_pRender82DE25C0;                // retail 82DE25C0 (+0xE: frame skipped)
extern void sub_82325850(float fDeltaTime);    // retail 82325850
extern void sub_823241A8(float fDeltaTime);    // retail 823241A8
extern void* sub_8256F128();                   // retail 8256F128 ST_cInterface::Create
extern void sub_8256F418(void* pSubtitles);    // retail 8256F418
extern void* sub_8232EAB8();                   // retail 8232EAB8 XUIFE singleton
extern void sub_82610390(void* pFrontEnd);     // retail 82610390
extern void sub_825AC290();                    // retail 825AC290
extern void* g_p82DE3F28;                      // retail 82DE3F28
extern void sub_824EC028(void* p);             // retail 824EC028
extern void* sub_8254F208();                   // retail 8254F208 SaveGame::cIORequestQueue::RetInstance
extern void sub_8254F348(void* pQueue);        // retail 8254F348
extern void* g_p82DE27E4;                      // retail 82DE27E4
extern void sub_823C4018(void* p);             // retail 823C4018

struct cStartupEvent_
{
    int* m_pId;
    int m_nFrame;
};

extern cStartupEvent_ g_EvtPreRender82CFE558;  // retail 82CFE558
extern cStartupEvent_ g_EvtRender82CFE570;     // retail 82CFE570
extern cStartupEvent_ g_EvtPostRender82CFE588; // retail 82CFE588
extern int* g_pNullEventId82E08EB4;            // retail 82E08EB4
extern int g_nRenderFrame82DE4D1C;             // retail 82DE4D1C
extern void sub_82710498(void* pEvent);        // retail 82710498 RWS::_SendMsg

// retail 826A6B50 (PROVISIONAL name): one rendered frame between the pre/render/post events.
void Startup_RenderFrame_826A6B50(float fDeltaTime)
{
    g_pRender82DE25C0[0xE] = 0;
    sub_82325850(fDeltaTime);
    if (g_pRender82DE25C0[0xE] == 0)
    {
        sub_823241A8(fDeltaTime);
        if (g_EvtPreRender82CFE558.m_pId != g_pNullEventId82E08EB4 && *g_EvtPreRender82CFE558.m_pId != 0)
            sub_82710498(&g_EvtPreRender82CFE558);
        g_EvtRender82CFE570.m_nFrame = g_nRenderFrame82DE4D1C;
        sub_8256F418(sub_8256F128());
        sub_82610390(sub_8232EAB8());
        sub_825AC290();
        sub_824EC028(g_p82DE3F28);
        if (g_EvtRender82CFE570.m_pId != g_pNullEventId82E08EB4 && *g_EvtRender82CFE570.m_pId != 0)
            sub_82710498(&g_EvtRender82CFE570);
        ++g_nRenderFrame82DE4D1C;
        if (g_EvtPostRender82CFE588.m_pId != g_pNullEventId82E08EB4 && *g_EvtPostRender82CFE588.m_pId != 0)
            sub_82710498(&g_EvtPostRender82CFE588);
    }
    sub_8254F348(sub_8254F208());
    sub_823C4018(g_p82DE27E4);
}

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

// retail 826A8940 (PROVISIONAL name): reads front-end movie nMovie into its own physical allocation.
extern const wchar_t* g_apMovieNames82BA6E60[];   // retail 82BA6E60 (first entry: XUIFrontEnd_MSGS.bik)
extern void* g_apMovieData82DE4F20[];             // retail 82DE4F20
extern unsigned g_anMovieSize82DE4F28[];          // retail 82DE4F28

void Startup_LoadMovie_826A8940(int nMovie)
{
    Fun_Runtime::cFile file;
    file.Open(g_apMovieNames82BA6E60[nMovie], GENERIC_READ, 0, (Fun_Runtime::eByteOrder)1);
    g_anMovieSize82DE4F28[nMovie] = (unsigned)file.GetSize();
    g_apMovieData82DE4F20[nMovie] = Fun_Runtime::AllocateNormalForced(g_anMovieSize82DE4F28[nMovie], 0x10, (eMemType)0x34);
    file.Read(g_apMovieData82DE4F20[nMovie], g_anMovieSize82DE4F28[nMovie]);
}
