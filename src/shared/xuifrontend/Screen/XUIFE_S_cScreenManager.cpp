// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/XUIFE_S_cScreenManager.cpp (raw-offset pass)
#include <string>
#include "fundamental/Memory.h"
extern void sub_82692FC0(void* pBuf);
extern void sub_82628508(void* pThis, void* pBuf, int a);
extern int XuiSceneGetBackScene(int hScene);
extern void sub_826E1318(int hObj, int hBack, int a);
extern int Linear_82692B58(int p0);
extern char Glob_820E6C00[]; // vtable
extern char Glob_820E6C10[]; // vtable

// retail 826282F8: PROVISIONAL name; pops nCount screens, re-parenting each new top scene's back scene
void XUIFE_S_cScreenManager_PopScreens_826282F8(void* pThis, int nCount)
{
    if (nCount == 0)
        return;
    do
    {
        char buf[0x1E0];
        sub_82692FC0(buf);
        *(void**)(buf + 0) = Glob_820E6C00;
        *(void**)(buf + 8) = Glob_820E6C10;
        sub_82628508(pThis, buf, 1);
        int hScene = *(int*)(buf + 4);
        if (hScene == 0)
        {
            Linear_82692B58((int)buf);
            return;
        }
        int hBack = XuiSceneGetBackScene(hScene);
        if (hBack != 0)
            sub_826E1318(*(int*)(buf + 4), hBack, 0xFD);
        Linear_82692B58((int)buf);
        nCount--;
    } while (nCount != 0);
}

// retail 8262A098: replaces the last 3 characters of the path (its extension) with L"xzp"
std::wstring sub_8262A098(std::wstring sPath)
{
    std::wstring sResult;
    sResult.assign(sPath.begin(), sPath.end() - 3);
    sResult.append(std::wstring(L"xzp"), 0, std::wstring::npos);
    return sResult;
}

extern void* sub_826212C0(void* pMem, std::wstring& sPath);
extern void sub_82621560(void* pThis, std::wstring& sPath);
extern void* g_p82DE44B0;    // retail 82DE44B0, current scene loader

// retail 8262A198: PROVISIONAL name; points the 0xC8-byte scene loader at the resolved path, creating it on first use
void XUIFE_S_cScreenManager_SetPath_8262A198(char* pThis, std::wstring sPath)
{
    std::wstring sCopy;
    sCopy.assign(sPath, 0, std::wstring::npos);
    std::wstring sResolved = sub_8262A098(sCopy);
    if (*(void**)(pThis + 0x48) == 0)
    {
        void* pLoader = 0;
        char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/XUIFE_S_cScreenManager.cpp", 0x393) char[0xC8];
        if (pMem != 0)
            pLoader = sub_826212C0(pMem, sResolved);
        *(void**)(pThis + 0x48) = pLoader;
    }
    else
    {
        sub_82621560(*(void**)(pThis + 0x48), sResolved);
    }
    g_p82DE44B0 = *(void**)(pThis + 0x48);
}
