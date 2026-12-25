// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/Fade/XUIFE_S_F_cFade.cpp (raw-offset pass; class not modelled)
// owner evidence: source_paths.txt lists xuife_s_f_cfade.cpp; constructor 82676D60 (L"Fade", L"Video", L"LoadingText",
// L"Loading.bik"); the members below follow it directly

#include <xtl.h>
#include <xui.h>
#include <string>

extern char Glob_820E6240[];
extern char Glob_820E657C[];
extern int g_n82D94DD8;                  // retail 82D94DD8 (non-zero when a global object exists)
extern char g_b82DE44F2;                 // retail 82DE44F2
extern char g_b82BA6426;                 // retail 82BA6426
extern void sub_8261AF98(void* pThis, int a);
extern void sub_8261B0D8(void* pThis, int a);
extern int sub_827438A0(long long* pCounter); // retail 827438A0: stores timebase, returns 1
extern void* XUIFE_SingletonInstance_82692260();
extern void* sub_82695410(void* pSingleton, HXUIOBJ hChild);
extern void sub_8269B298(float fValue, void* pThis);
extern void* XUIFE_XUI_cElement_FindChild_82690F68(char* pThis, const std::wstring& rName);
extern std::wstring* sub_826526C0(void* pOut, const std::wstring* pIn);
extern int sub_8237A240(void* pThis, const wchar_t* pName, unsigned nAccess, int a, int b); // cFile::Open
extern int GetFileSizeEx(int hFile, __int64* pSize);
extern int* sub_8240E880();

extern char Glob_820E61E8[];
extern char Glob_820E6228[];
extern char Glob_820E6230[];
extern char Glob_820E6234[];
extern char Glob_820E6238[];
extern char Glob_82088280[];
extern int g_n82DE44A8;                  // instance counter
extern char* g_p82DE3EA8;                // retail 82DE3EA8 (unmodeled global object; non-null while loading)
extern char* g_pUnknown82DE2674;         // retail 82DE2674 (cGameManager instance)
extern char* g_pUnknown82DE3F3C;         // retail 82DE3F3C (unmodeled global object)
extern void XUIFE_XUI_cVideo_Stop_82625B18(void* pVideo);
extern void sub_82625D48(void* p);
extern void sub_82625AA8();
extern int CloseHandle(int hObj);
extern void Linear_8261B1C0(void* pThis);
extern void Linear_8261B080(void* pThis);

// retail 82676D60: PROVISIONAL name; screen constructor (secondary bases at +0x10/+0x18, virtual base offset at +0x14).
// Looks up the "Fade", "Video" and "LoadingText" children, opens Loading.bik and records its size.
void* XUIFE_S_F_cFade_Ctor_82676D60(char* pThis, int a, char* pParam)
{
    __int64 nTime;
    HXUIOBJ hChild = 0;
    char* pSub10 = pThis + 0x10;
    char* pSub18 = pThis + 0x18;
    *(void**)(pThis + 0x1C) = Glob_820E6240;
    *(void**)(pThis + 0x14) = Glob_820E657C;
    *(void**)(pThis + 0x50) = Glob_820E61E8;
    g_n82DE44A8 += 2;
    *(int*)(pThis + 0x54) = 0;
    *(int*)(pThis + 4) = 0;
    *(void**)pThis = Glob_820E61E8;
    *(int*)(pThis + 8) = a;
    *(char**)(pThis + 0xC) = pParam;
    sub_8261AF98(pSub10, 0);
    sub_8261B0D8(pSub18, 0);
    *(void**)pThis = Glob_820E6228;
    *(void**)pSub10 = Glob_820E6230;
    *(void**)pSub18 = Glob_820E6234;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 0x14) + 4) + 0x14) = Glob_820E6238;
    char* pHandle = pThis + 0x38;
    *(void**)pHandle = Glob_82088280;
    *(int*)(pHandle + 4) = -1;
    *(int*)(pThis + 0x28) = 0;
    sub_827438A0(&nTime);
    *(__int64*)(pThis + 0x20) = nTime;
    {
        std::wstring sName(L"Fade");
        XuiElementGetChildById(*(HXUIOBJ*)(pParam + 4), sName.c_str(), &hChild);
        *(void**)(pThis + 0x2C) = sub_82695410(XUIFE_SingletonInstance_82692260(), hChild);
    }
    sub_8269B298(1.0f, *(char**)(pThis + 0x2C) + 4);
    {
        std::wstring sName(L"Video");
        *(void**)(pThis + 0x30) = XUIFE_XUI_cElement_FindChild_82690F68(pParam, sName);
    }
    sub_8269B298(0.0f, *(char**)(pThis + 0x30) + 4);
    {
        std::wstring sName(L"LoadingText");
        XuiElementGetChildById(*(HXUIOBJ*)(pParam + 4), sName.c_str(), &hChild);
        *(void**)(pThis + 0x34) = sub_82695410(XUIFE_SingletonInstance_82692260(), hChild);
    }
    sub_8269B298(0.0f, *(char**)(pThis + 0x34) + 4);
    {
        std::wstring sFile(L"Loading.bik");
        char aPath[0x20];
        std::wstring* pPath = sub_826526C0(aPath, &sFile);
        sub_8237A240(pHandle, pPath->c_str(), 0x80000000, 0, 1);
    }
    __int64 nSize = 0;
    GetFileSizeEx(*(int*)(pThis + 0x3C), &nSize);
    *(int*)(pThis + 0x48) = 0;
    *(char*)(pThis + 0x4C) = 0;
    *(char*)(pThis + 0x4D) = 0;
    *(int*)(pThis + 0x44) = (int)nSize;
    *(char*)(pThis + 0x4E) = 1;
    if (g_n82D94DD8 != 0)
    {
        int* pObj = sub_8240E880();
        if (pObj != 0)
            (*(void (**)(void*))(*pObj + 0x28))(pObj);
    }
    g_b82DE44F2 = 0;
    g_b82BA6426 = 1;
    return pThis;
}

// retail 826770E0: PROVISIONAL name; destructor body (no delete): resets the three vtables, stops the video, releases
// the handle wrapper at +0x38 and the two sub-objects at +0x18/+0x10
void XUIFE_S_F_cFade_Dtor_826770E0(char* pThis)
{
    char* pSub10 = pThis + 0x10;
    char* pSub18 = pThis + 0x18;
    *(void**)pThis = Glob_820E6228;
    *(void**)pSub10 = Glob_820E6230;
    *(void**)pSub18 = Glob_820E6234;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 0x14) + 4) + 0x14) = Glob_820E6238;
    if (*(unsigned char*)(pThis + 0x4D) != 0)
    {
        XUIFE_XUI_cVideo_Stop_82625B18(*(void**)(pThis + 0x30));
        *(char*)(pThis + 0x4D) = 0;
    }
    void* pVid = *(void**)(pThis + 0x48);
    if (pVid != 0)
    {
        sub_82625D48(pVid);
        *(int*)(pThis + 0x48) = 0;
        sub_82625AA8();
    }
    char* pHandle = pThis + 0x38;
    if (*(int*)(pHandle + 4) != -1)
    {
        CloseHandle(*(int*)(pHandle + 4));
        *(int*)(pHandle + 4) = -1;
    }
    *(void**)pHandle = Glob_82088280;
    if (*(int*)(pHandle + 4) != -1)
    {
        CloseHandle(*(int*)(pHandle + 4));
        *(int*)(pHandle + 4) = -1;
    }
    Linear_8261B1C0(pSub18 + 8);
    Linear_8261B080(pSub10 + 8);
    *(void**)pThis = Glob_820E61E8;
    --g_n82DE44A8;
}

// retail 826771D8: PROVISIONAL name; calls virtual slot 0x2C, then either flags the loading object (+0x95, +0x1C) or
// forwards the global (82DE3F3C) to virtual slot 0x150 of the game manager
void XUIFE_S_F_cFade_Finish_826771D8(char* pThis)
{
    (*(void (**)(void*))(*(int*)pThis + 0x2C))(pThis);
    if (g_p82DE3EA8 == 0)
    {
        if (g_pUnknown82DE2674 != 0)
            (*(void (**)(void*, void*))(*(int*)g_pUnknown82DE2674 + 0x150))(g_pUnknown82DE2674, g_pUnknown82DE3F3C);
        return;
    }
    g_p82DE3EA8[0x95] = 1;
    g_p82DE3EA8[0x1C] = 1;
}
