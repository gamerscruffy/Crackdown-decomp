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
extern void* Glob_82000798[];        // retail 82000798 (holds the device-side object pointer)
extern void sub_826BB4F0(void* pDevice, int nResource, int nFlags);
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
extern int sub_825F4518(void* pDevice, const char* pFile, int* pMacros, const char* pEntry, int b, int* pOut);
extern int sub_825F4708(void* pDevice, const char* pFile, int* pMacros, const char* pEntry, int b, int* pOut);

// retail 82283600 - PROVISIONAL name: take a reference on the shared Bink YCrCb shaders, compiling them on first use; 0 on failure
int XUIFE_XUI_cVideo_AcquireShared_82283600(void* pDevice)
{
    ++g_nVideoRefCount_82DE2564;
    if (g_nVideoRefCount_82DE2564 < 2)
    {
        if ((g_pVideoResource_82DE2568 == 0 &&
             sub_825F4708(pDevice, "d:\\bink\\binkshaders.fx", 0, "YCrCbToRGBNoPixelAlpha", 0, (int*)&g_pVideoResource_82DE2568) < 0) ||
            (g_pVideoResource_82DE256C == 0 &&
             sub_825F4708(pDevice, "d:\\bink\\binkshaders.fx", 0, "YCrCbAToRGBA", 0, (int*)&g_pVideoResource_82DE256C) < 0) ||
            (g_pVideoResource_82DE2570 == 0 &&
             sub_825F4518(pDevice, "d:\\bink\\binkshaders.fx", 0, "PositionAndTexCoordPassThrough", 0, (int*)&g_pVideoResource_82DE2570) < 0))
        {
            sub_82283570();
            return 0;
        }
    }
    return 1;
}
extern void sub_82625AA8();
extern char* ST_cInterface_Create();
extern void sub_8256AC20(void* pThis, void* pArg);
extern float g_f82CFE058;    // retail 82CFE058
extern int g_n82BA6ECC;      // retail 82BA6ECC
extern int g_n82DE44B4;      // retail 82DE44B4
extern char g_b82D775E6;     // retail 82D775E6
extern char g_b82D775E7;     // retail 82D775E7

// retail 82283F68 - PROVISIONAL name: advance to the next of the 0x20-byte slots (four resource refs each; wraps to slot 0)
// and release the resource behind every non-null ref
void XUIFE_XUI_cVideo_ReleaseNextSlot_82283F68(char* pThis)
{
    int nNext = *(int*)(pThis + 0x54) + 1;
    if (*(int*)(pThis + 0x40) <= nNext || *(int*)(pThis + nNext * 0x20) == 0)
        nNext = 0;
    int* pSlot = (int*)(pThis + nNext * 0x20);
    for (int i = 0; i < 4; ++i)
    {
        if (pSlot[i] != 0)
        {
            int nRes = *(int*)(pSlot[i] + 8);
            if (nRes != 0)
                sub_826BB4F0(*(void**)Glob_82000798, nRes, 5);
        }
    }
}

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
        XUIFE_XUI_cVideo_ReleaseNextSlot_82283F68(pThis + 0x58);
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

extern int* Glob_82DE44BC[3];     // retail 82DE44BC: per-pool base pointers
extern unsigned Glob_82DE44C8[3]; // retail 82DE44C8: per-pool bump cursor
extern unsigned Glob_82DE44D4[3]; // retail 82DE44D4: per-pool allocation counts
extern unsigned Glob_82DE44E0;    // retail 82DE44E0: pool size limit
extern void sub_8267FAA0(void* pInstance, void** ppBuffer); // retail 8267FAA0

// retail 82625C08 - PROVISIONAL name: aligned allocation of nSize bytes - tries a bump allocation from one of three pools,
// else falls back to FunMalloc / FunMalloc_Contiguous and registers the block with the video list; guarded by the lock
void* XUIFE_Video_Alloc_82625C08(unsigned nSize, unsigned nAlign, unsigned char bContiguous)
{
    void** pLock = (void**)XUIFE_Video_GetLock_82624C10();
    ((void (*)(void*))(*(void***)pLock)[0])(pLock);
    unsigned nAligned = 0;
    void* pResult = 0;
    int i;
    for (i = 0; i < 3; ++i)
    {
        if (Glob_82DE44BC[i] != 0)
        {
            nAligned = (Glob_82DE44C8[i] + nAlign - 1) & ~(nAlign - 1);
            if (nAligned + nSize < Glob_82DE44E0)
                break;
        }
    }
    if (i < 3)
    {
        Glob_82DE44C8[i] = nAligned + nSize;
        pResult = (void*)(*(unsigned*)Glob_82DE44BC[i] + nAligned);
        Glob_82DE44D4[i] = Glob_82DE44D4[i] + 1;
    }
    if (pResult == 0)
    {
        void* pBuf;
        if (bContiguous != 0)
            pBuf = Fun_Runtime::FunMalloc_Contiguous(nSize, nAlign, (eMemType)0x36, 4, Fun_Runtime::eMemCtorType_None, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\XUI/XUIFE_XUI_cVideo.cpp", 0x308);
        else
            pBuf = Fun_Runtime::FunMalloc(nSize, nAlign, (eMemType)0x35, false, Fun_Runtime::eMemCtorType_None, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\XUI/XUIFE_XUI_cVideo.cpp", 0x30A);
        sub_8267FAA0(XUIFE_Video_GetInstance_82624CD0(), &pBuf);
        pResult = pBuf;
    }
    pLock = (void**)XUIFE_Video_GetLock_82624C10();
    ((void (*)(void*))(*(void***)pLock)[3])(pLock);
    return pResult;
}
