// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/Fade/XUIFE_S_F_cFade.cpp (raw-offset pass; class not modelled)
// owner evidence: source_paths.txt lists xuife_s_f_cfade.cpp; constructor 82676D60 (L"Fade", L"Video", L"LoadingText",
// L"Loading.bik"); the members below follow it directly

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
