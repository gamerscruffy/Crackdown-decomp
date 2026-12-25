// Lazily created HUD singleton accessors (static-local style guard). PROVISIONAL names; owner classes unidentified.
#include "fundamental/Memory.h"
#include <xtl.h>
#include <math.h>

extern void* sub_823D2248(void* pThis);
extern void* sub_823D38D8(void* pThis);
extern void* sub_823DD9A8(char* pThis);
extern void* sub_823F5250(void* pThis);
extern void* sub_823ECEA0(void* pThis);
extern void* sub_823FA660(void* pThis);
extern void* cAllocator_Allocate_824032A8(void* pThis, unsigned n);
extern void* cAllocator_Allocate_82403A28(void* pThis, unsigned n);
extern char Glob_820E62D4[];
extern char Glob_82083EB0[];
extern char Glob_820A805C[];
extern char Glob_8207C2F0[];
extern char Glob_820A7FA0[];
extern char* s_apPromptInstances_835AA660[];
extern char Glob_820A7FA8[];
extern char Glob_820A7BC8[];
extern char Glob_820A7BD8[];
extern char Glob_820A7AF0[];
extern void HUDElementBase_Init_823D5F98(void* pThis);
// retail 823D0508 - PROVISIONAL name: +0x20 = angle fraction of a time wrapped to one minute
void sub_823D0508(void* pThis, double fTime)
{
    *(float*)((char*)pThis + 0x20) = (float)fmod(fTime, 60.0) * -0.016666668f;
}
struct sHUDBufferSlot;
extern sHUDBufferSlot* ReplaceBuffer_82407DD0(sHUDBufferSlot* pThis, char* pNew);
struct HUD_cManagerCmdObj;
extern HUD_cManagerCmdObj* HUD_cManagerCmdObj_Ctor_823FEC48(HUD_cManagerCmdObj* pThis);

// retail 823D2370
void* HUD_SingletonInstance_823D2370()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Base/HUD_cImage.cpp", 0x326) char[0x10]) ? sub_823D2248(pMem) : 0;
    return s_pInstance;
}

// retail 823D37D0
void* HUD_SingletonInstance_823D37D0()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cText.h", 0x2b) char[0x10]) ? sub_823D38D8(pMem) : 0;
    return s_pInstance;
}

// retail 823DD910
void* HUD_SingletonInstance_823DD910()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cMessage.cpp", 0x4d) char[0x38]) ? sub_823DD9A8((char*)pMem) : 0;
    return s_pInstance;
}

// retail 823E8D28
void* HUD_SingletonInstance_823E8D28()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Component/HUD_cTargeting.h", 0x24) char[0x140]) ? sub_823F5250(pMem) : 0;
    return s_pInstance;
}

// retail 823ECE08
void* HUD_SingletonInstance_823ECE08()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cMap.cpp", 0x5d5) char[0x4f8]) ? sub_823ECEA0(pMem) : 0;
    return s_pInstance;
}

// retail 823FAE40
void* HUD_SingletonInstance_823FAE40()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cAchievement.cpp", 0x559) char[0x64c0]) ? sub_823FA660(pMem) : 0;
    return s_pInstance;
}

// retail 823FEBB0
void* HUD_SingletonInstance_823FEBB0()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\HUD_cManager.cpp", 0x59) char[0x40]) ? HUD_cManagerCmdObj_Ctor_823FEC48((HUD_cManagerCmdObj*)pMem) : 0;
    return s_pInstance;
}

// Empty std::map head node: self-linked, black, flagged nil (colour +0x2C, nil +0x2D).
static inline char* HUD_InitConfigTree(char* pTree)
{
    char* pHead = (char*)cAllocator_Allocate_824032A8(pTree + 1, 1);
    if (pHead) *(void**)pHead = 0;
    if (pHead + 4) *(void**)(pHead + 4) = 0;
    if (pHead + 8) *(void**)(pHead + 8) = 0;
    pHead[0x2d] = 0;
    pHead[0x2c] = 1;
    *(char**)(pTree + 4) = pHead;
    pHead[0x2d] = 1;
    *(char**)(pHead + 4) = pHead;
    *(char**)pHead = pHead;
    *(char**)(pHead + 8) = pHead;
    *(int*)(pTree + 8) = 0;
    return pTree;
}

static inline void* HUD_BuildConfig()
{
    char* pMem = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cConfig.h", 0x9f) char[0xc];
    return pMem ? HUD_InitConfigTree(pMem) : 0;
}

// retail 823CF528
void* HUD_SingletonInstance_823CF528()
{
    static void* s_pInstance = HUD_BuildConfig();
    return s_pInstance;
}

// retail 823224B0 -- one prompt object per player index
void* HUD_cPrompt_GetInstance_823224B0(int iPlayer) // PROVISIONAL name (HUD_cPrompt.h allocation)
{
    if (!s_apPromptInstances_835AA660[iPlayer])
    {
        char* p = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD\\Component\\HUD_cPrompt.h", 0x38) char[0x40];
        if (p)
        {
            char* pSub = p + 4;
            *(void**)pSub = Glob_820E62D4;
            *(int*)(pSub + 0xc) = 0;
            *(char**)(pSub + 4) = pSub;
            *(char**)(pSub + 8) = pSub;
            *(void**)(p + 0x14) = Glob_82083EB0;
            p[0x18] = 0;
            *(void**)p = Glob_820A805C;
            *(void**)(p + 0x14) = Glob_8207C2F0;
            char* pList = p + 0x1c;
            void** pHead = (void**)cAllocator_Allocate_82403A28(pList, 1);
            if (pHead) pHead[0] = pHead;
            if (pHead + 1) pHead[1] = pHead;
            *(void***)(pList + 4) = pHead;
            *(int*)(pList + 8) = 0;
            char* pTail = p + 0x28;
            *(void**)pTail = Glob_820A7FA0;
            *(int*)(pTail + 8) = 0;
            *(int*)(pTail + 0xc) = 0;
            *(int*)(pTail + 0x10) = 0;
            *(int*)(p + 0x3c) = 1;
        }
        s_apPromptInstances_835AA660[iPlayer] = p;
    }
    return s_apPromptInstances_835AA660[iPlayer];
}

static inline void* HUD_BuildMessage()
{
    char* p = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cMessage.cpp", 0x1f) char[0x44];
    if (p)
    {
        char* pSub = p + 4;
        *(void**)pSub = Glob_820E62D4;
        *(int*)(pSub + 0xc) = 0;
        *(char**)(pSub + 4) = pSub;
        *(char**)(pSub + 8) = pSub;
        *(void**)(p + 0x14) = Glob_82083EB0;
        p[0x18] = 0;
        *(void**)p = Glob_820A7FA8;
        *(void**)(p + 0x14) = Glob_8207C2F0;
        char* pTail = p + 0x1c;
        *(void**)pTail = Glob_820A7FA0;
        *(int*)(pTail + 8) = 0;
        *(int*)(pTail + 0xc) = 0;
        *(int*)(pTail + 0x10) = 0;
        *(int*)(p + 0x34) = 0;
        *(int*)(p + 0x38) = 0;
        *(int*)(p + 0x3c) = 0;
        *(int*)(p + 0x40) = 0;
    }
    return p;
}

// retail 823DD660
void* HUD_SingletonInstance_823DD660()
{
    static void* s_pInstance = HUD_BuildMessage();
    return s_pInstance;
}

static inline void* HUD_BuildTimedImage()
{
    char* p = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cImage.h", 0x11e) char[0x28];
    if (p)
    {
        HUDElementBase_Init_823D5F98(p);
        char* pSlot = p + 0x18;
        p[4] = 0;
        *(void**)p = Glob_820A7BC8;
        *(void**)pSlot = Glob_820A7BD8;
        *(int*)(pSlot + 4) = 0;
        *(float*)(p + 0x20) = 0.0f;
        void** pCallback = (void**)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x1e7) char[0xc];
        if (pCallback)
        {
            pCallback[1] = p;
            pCallback[0] = Glob_820A7AF0;
            pCallback[2] = (void*)sub_823D0508;
        }
        ReplaceBuffer_82407DD0((sHUDBufferSlot*)pSlot, (char*)pCallback);
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        *(long long*)(p + 8) = now.QuadPart;
        *(long long*)(p + 0x10) = now.QuadPart;
        p[4] = 1;
    }
    return p;
}

// retail 823D0228
void* HUD_SingletonInstance_823D0228()
{
    static void* s_pInstance = HUD_BuildTimedImage();
    return s_pInstance;
}
