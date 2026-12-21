// z:\rtw\depts\prog\libraries\shared\xuifrontend\XUI/XUIFE_XUI_cVideo.cpp (part)
#include "fundamental/Memory.h"

// 0x10-byte lazily created object (PROVISIONAL: owner class unidentified; only the first word stays unset by this constructor).
struct XUIFE_VideoList
{
    unsigned m_Unknown00;
    unsigned m_Unknown04;
    unsigned m_Unknown08;
    unsigned m_Unknown0C;

    XUIFE_VideoList()
    {
        m_Unknown04 = 0;
        m_Unknown08 = 0;
        m_Unknown0C = 0;
    }
    void* operator new(size_t nSize, eMemType eType, const char* pFile, int nLine)
    {
        return ::operator new(nSize, eType, pFile, nLine);
    }
};

extern char Vtbl_8209EE30[];
extern void sub_82B672E4(void* pThis); // retail 82B672E4 (import thunk)

static __forceinline void* XUIFE_Video_BuildLock_82624C10()
{
    int* pMem = (int*)new((eMemType)0x34, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\XUI/XUIFE_XUI_cVideo.cpp", 0x11A) char[0x20];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[0] = Vtbl_8209EE30;
    sub_82B672E4(pMem + 1);
    return pMem;
}

// retail 82624C10 - PROVISIONAL name: lazily creates a 0x20-byte lock-style object (vtable 8209EE30, import-initialised member at +4; line 0x11A).
void* XUIFE_Video_GetLock_82624C10()
{
    static void* s_pInstance = XUIFE_Video_BuildLock_82624C10();
    return s_pInstance;
}

// retail 82624CD0 - PROVISIONAL name: lazily creates the object (line 0x128).
XUIFE_VideoList* XUIFE_Video_GetInstance_82624CD0()
{
    static XUIFE_VideoList* s_pInstance = new((eMemType)0x34, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\XUI/XUIFE_XUI_cVideo.cpp", 0x128) XUIFE_VideoList;
    return s_pInstance;
}

extern void sub_82283E58(void* pThis);
extern void sub_82283F68();
extern char* XUIFE_SingletonInstance_82282BA0();
extern void D3DDevice_BlockUntilIdle(void* pDevice);
extern void sub_82B6ACB0(void* pThis);
extern void sub_822836E8(void* pDevice, void* pThis);
extern int g_nVideoRefCount_82DE2564;       // retail 82DE2564 (PROVISIONAL name)
extern void* g_pVideoResource_82DE2568;     // retail 82DE2568
extern void* g_pVideoResource_82DE256C;     // retail 82DE256C
extern void* g_pVideoResource_82DE2570;     // retail 82DE2570

// retail 82283570 - PROVISIONAL name: release the three shared video resources when the last user goes
void sub_82283570()
{
    if (g_nVideoRefCount_82DE2564 != 0 && --g_nVideoRefCount_82DE2564 == 0)
    {
        if (g_pVideoResource_82DE2568 != 0)
        {
            D3DResource_Release((D3DResource*)g_pVideoResource_82DE2568);
            g_pVideoResource_82DE2568 = 0;
        }
        if (g_pVideoResource_82DE256C != 0)
        {
            D3DResource_Release((D3DResource*)g_pVideoResource_82DE256C);
            g_pVideoResource_82DE256C = 0;
        }
        if (g_pVideoResource_82DE2570 != 0)
        {
            D3DResource_Release((D3DResource*)g_pVideoResource_82DE2570);
            g_pVideoResource_82DE2570 = 0;
        }
    }
}
extern void sub_82625AA8();
extern char* ST_cInterface_Create();
extern void sub_8256AC20(void* pThis, void* pArg);
extern float g_f82CFE058;    // retail 82CFE058
extern int g_n82BA6ECC;      // retail 82BA6ECC
extern int g_n82DE44B4;      // retail 82DE44B4
extern char g_b82D775E6;     // retail 82D775E6
extern char g_b82D775E7;     // retail 82D775E7

// retail 82625B18: PROVISIONAL name; stops playback, releasing the device-side video when one is active
void XUIFE_XUI_cVideo_Stop_82625B18(char* pThis)
{
    int nState = *(int*)(pThis + 0x11C);
    if (nState == 0)
        return;
    *(float*)(pThis + 0x114) = g_f82CFE058;
    if (nState == 2)
    {
        sub_82283E58(pThis + 0x58);
        sub_82283F68();
        D3DDevice_BlockUntilIdle(*(void**)(XUIFE_SingletonInstance_82282BA0() + 0x78));
        sub_82B6ACB0(*(void**)(pThis + 0x54));
        sub_822836E8(*(void**)(XUIFE_SingletonInstance_82282BA0() + 0x78), pThis + 0x58);
        sub_82283570();
        D3DDevice_BlockUntilIdle(*(void**)(XUIFE_SingletonInstance_82282BA0() + 0x78));
        sub_82625AA8();
        ++g_n82BA6ECC;
        if (*(int*)(pThis + 0x50) == 0)
            --g_n82DE44B4;
    }
    void* pHeld = *(void**)(pThis + 0x164);
    if (pHeld != 0)
    {
        sub_8256AC20(ST_cInterface_Create() + 0x24, pHeld);
        *(void**)(pThis + 0x164) = 0;
    }
    *(int*)(pThis + 0x11C) = 0;
    g_b82D775E7 = 0;
    g_b82D775E6 = 0;
}

extern void sub_82625D48(void* p);

static void ReleaseVideoBuffer(void** ppBuffer, void* pResource)
{
    if (*ppBuffer != 0)
    {
        sub_82625D48(pResource);
        if (*ppBuffer != 0)
        {
            Fun_Runtime::cMemoryBlock block(*ppBuffer, Fun_Runtime::eMemCtorType_New);
            block.Deallocate();
            *ppBuffer = 0;
        }
    }
}

// retail 822836E8 - PROVISIONAL name: free the four buffers of each of pThis' +0x40 video entries.
void sub_822836E8(void* pDevice, void* pThis)
{
    char* p = (char*)pThis;
    for (int i = 0; i < *(int*)(p + 0x40); ++i)
    {
        void** ppBuffers = (void**)(p + 8 + i * 0x20) - 2;
        void** ppResources = (void**)(p + 0x68 + i * 0x30 - 0xC);
        ReleaseVideoBuffer(&ppBuffers[0], ppResources[0]);
        ReleaseVideoBuffer(&ppBuffers[1], ppResources[3]);
        ReleaseVideoBuffer(&ppBuffers[2], ppResources[6]);
        ReleaseVideoBuffer(&ppBuffers[3], ppResources[9]);
    }
}
